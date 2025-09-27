{-# LANGUAGE OverloadedStrings #-}  -- Enables string literals to be used as different string types like Text or ByteString
import Codec.Picture                -- Provides image generation and pixel manipulation via JuicyPixels
import System.Directory (createDirectoryIfMissing)  -- For creating output folders if they do not exist
import Control.Monad (forM_)       -- forM_ is a monadic loop used to iterate with effects (e.g., IO actions)
import Data.Char (isDigit)         -- Not used in current version, can be removed unless needed later

-- Define grid constants
gridSize, cellSize, imageSize :: Int
gridSize  = 50                     -- Number of cells along one side of the grid
cellSize  = 10                     -- Pixel dimensions of each cell
imageSize = gridSize * cellSize   -- Total image dimensions in pixels

-- Define grid type alias: a 2D matrix of integers where 0 = dead, 1 = alive
type Grid = [[Int]]

-- Assign a pixel color based on cell state: dead = white, alive = blue
colorFor :: Int -> PixelRGB8
colorFor 0 = PixelRGB8 255 255 255  -- Dead cells are white
colorFor 1 = PixelRGB8   0   0 255  -- Live cells are blue
colorFor _ = PixelRGB8   0   0   0  -- Fallback for invalid state (should not occur)

-- Given a list of (x,y) coordinates, produce a grid with 1s at those positions, 0 elsewhere
place :: [(Int,Int)] -> Grid
place pts =
  [ [ if (x,y) `elem` pts then 1 else 0
    | x <- [0..gridSize-1] ]
  | y <- [0..gridSize-1] ]

-- Data structure to compute grid bounds for centering patterns
data Bounds = Bounds {minX::Int, maxX::Int, minY::Int, maxY::Int}

-- Centers a list of (x,y) coordinates in the middle of the fixed-size grid
centerCoords :: [(Int,Int)] -> Grid
centerCoords pts = place (map shift pts)
  where
    xs = map fst pts
    ys = map snd pts
    b  = Bounds (minimum xs) (maximum xs) (minimum ys) (maximum ys)
    width   = maxX b - minX b + 1
    height  = maxY b - minY b + 1
    offsetX = (gridSize - width) `div` 2 - minX b  -- Shift to horizontally center
    offsetY = (gridSize - height) `div` 2 - minY b -- Shift to vertically center
    shift (x,y) = (x + offsetX, y + offsetY)       -- Apply calculated shift to each point

-- Count the number of live neighbors around a given cell (x,y) using Moore neighborhood
countNeighbors :: Grid -> (Int,Int) -> Int
countNeighbors g (x,y) = sum
  [ g!!iy!!ix
  | dx <- [-1..1], dy <- [-1..1]
  , let ix = (x+dx) `mod` gridSize  -- Wrap around edges (toroidal)
  , let iy = (y+dy) `mod` gridSize
  , (dx,dy) /= (0,0) ]

-- Apply the Game of Life rules to generate the next grid state
nextGen :: Grid -> Grid
nextGen g =
  [ [ let n = countNeighbors g (x,y) in
        if g!!y!!x == 1
          then if n==2||n==3 then 1 else 0  -- Live cell survives with 2 or 3 neighbors
          else if n==3 then 1 else 0        -- Dead cell becomes live with exactly 3 neighbors
    | x <- [0..gridSize-1] ]
  | y <- [0..gridSize-1] ]

-- Evolve a grid over t generations
evolve :: Int -> Grid -> Grid
evolve 0 g = g
evolve t g = evolve (t-1) (nextGen g)

-- Detect the period of an oscillator pattern by simulating generations until the initial grid reappears
periodOf :: Grid -> Int
periodOf g0 = go 1 (nextGen g0)
  where
    go n g
      | g == g0    = n              -- Period found when grid repeats initial state
      | otherwise  = go (n+1) (nextGen g)

-- Convert a grid into a raster image by mapping each cell to a colored pixel block
matrixToImage :: Grid -> Image PixelRGB8
matrixToImage mat = generateImage pixelAt imageSize imageSize
  where
    pixelAt x y = let row = y `div` cellSize
                      col = x `div` cellSize
                  in colorFor ((mat !! row) !! col)

-- Predefined oscillator patterns along with their initial configurations
patterns :: [(String, Grid)]
patterns =
  [ ("block",           centerCoords [(1,1),(1,2),(2,1),(2,2)])
  , ("blinker",         centerCoords [(1,1),(1,2),(1,3)])
  , ("beacon",          centerCoords [(1,1),(1,2),(2,1),(3,4),(4,3),(4,4)])
  , ("pentadecathlon",  centerCoords [(1,3),(1,8),(2,1),(2,2),(2,4),(2,5),(2,6),(2,7),(2,9),(2,10),(3,3),(3,8)])
  , ("octagon2",        centerCoords [(1,4),(1,5),(2,3),(2,6),(3,2),(3,7),(4,1),(4,8),(5,1),(5,8),(6,2),(6,7),(7,3),(7,6),(8,4),(8,5)])
  , ("toad",            centerCoords [(1,0),(2,0),(3,0),(0,1),(1,1),(2,1)])
  , ("pinwheel",        centerCoords
      [ (1,7),(1,8),(2,7),(2,8)
      , (4,5),(4,6),(4,7),(4,8)
      , (5,1),(5,2),(5,4),(5,9)
      , (6,1),(6,2),(6,4),(6,7),(6,9)
      , (7,4),(7,8),(7,9),(7,11),(7,12)
      , (8,4),(8,6),(8,9),(8,11),(8,12)
      , (9,5),(9,6),(9,7),(9,8)
      , (11,5),(11,6),(12,5),(12,6)
      ])
  , ("35P52",           centerCoords [(1,3),(2,3),(2,4),(2,5),(3,6),(3,16),(3,17),(4,5),(4,6),(4,16),(5,14),(5,16),(6,9),(6,10),(6,14),(6,15),(7,8),(8,7),(9,8),(9,10),(10,8),(12,3),(12,4),(13,2),(13,4),(14,2),(14,12),(14,13),(15,1),(15,2),(15,12),(16,13),(16,14),(16,15),(17,15)])
  ]

-- Main program: generates PNG frames of each oscillator over its period
main :: IO ()
main = forM_ patterns $ \(name, initGrid) -> do
  let period = periodOf initGrid                         -- Dynamically determine the oscillator period
  let dir    = "oscillator_" ++ name                     -- Output folder for image frames
  createDirectoryIfMissing True dir                      -- Create directory if it doesn't exist
  putStrLn $ "Generating '" ++ name ++ "' (period " ++ show period ++ ")"
  forM_ [0..period-1] $ \t -> do                         -- Loop through each generation
    let grid = evolve t initGrid                         -- Generate the t-th generation grid
    let img  = matrixToImage grid                        -- Convert grid to image
    let file = dir ++ "/gen" ++ show t ++ ".png"         -- Output filename
    savePngImage file (ImageRGB8 img)                    -- Save image to file
    putStrLn $ "  saved " ++ file                        -- Print confirmation
