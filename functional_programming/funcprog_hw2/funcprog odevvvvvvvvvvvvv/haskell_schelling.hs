{-
  ---------------------------------------------------------------------------
  𝐒𝐜𝐡𝐞𝐥𝐥𝐢𝐧𝐠 𝐒𝐞𝐠𝐫𝐞𝐠𝐚𝐭𝐢𝐨𝐧 𝐒𝐢𝐦𝐮𝐥𝐚𝐭𝐢𝐨𝐧  (pure-functional, performant)

  • Representation: a boxed `Vector (Vector Int)` where
        0 = empty, 1 = red, 2 = blue
  • Happiness rule: an agent is happy when at least 40 % of the surrounding
    Moore neighbourhood (≤ 8 cells) shares its colour.
  • Loop: iterate through all agents, move every unhappy one to a random
    empty cell that would make it happy, stop early when the grid no longer
    changes or after a hard cap of iterations.
  • Output: after each pass the program prints the global happiness score
    (percentage of happy agents).  Julia is later used to visualise the
    *final* `cells_out.txt`; we produced a short screencast by temporarily
    adding `savefig` to the Julia heat-map code, then reverted the file.
  • Dependencies: vector ≥ 0.13 and random ≥ 1.2   (install with
        cabal install --lib vector random)
  ---------------------------------------------------------------------------
-}
{-# LANGUAGE FlexibleContexts #-}                            -- enable extra typeclass tricks needed by Vector’s (!) and (//)
import System.Environment (getArgs)                          -- grab command-line arguments (input + output filenames)
import System.IO                                             -- perform strict file I/O
import Data.Vector (Vector, (!), (//), fromList, toList)      -- boxed Vector: constant-time indexing, update splice (//), builders
import qualified Data.Vector as V                            -- shorter qualified name “V”
import System.Random                                         -- randomRIO for uniform empty-cell selection
import Control.Monad (foldM)                                 -- monadic fold used to thread IO through agent updates

main :: IO ()                                                -- entry point that returns an IO action
main = do                                                    -- begin imperative IO block
  args <- getArgs                                            -- read CLI args; we expect two filenames
  case args of                                               -- pattern-match on the list
    [inp, out] -> do                                         -- exactly two files provided
      txt <- readFile inp                                    -- read initial grid text
      let grid = readGrid txt                                -- parse into Vector (Vector Int)
      final <- simulate grid 20                              -- run ≤20 iterations (early exit on convergence)
      writeFile out (writeGrid final)                        -- write resulting grid text for Julia
    _ -> putStrLn "Usage: haskell_schelling <inputFile> <outputFile>" -- help for wrong argument count

readGrid :: String -> Vector (Vector Int)                    -- convert plain text to 2-D vector of Ints
readGrid = fromList .                                        -- outer Vector (rows)
           map (fromList . map read . words) .               -- inner Vector (cols) after splitting & reading Int
           lines                                             -- split entire file by newline

writeGrid :: Vector (Vector Int) -> String                   -- inverse of readGrid: Vector → newline-separated text
writeGrid = unlines .                                        -- join rows with '\n'
            map (unwords . map show . toList) .              -- show each Int, join with spaces
            toList                                           -- convert outer Vector to list

isHappy :: Vector (Vector Int) -> (Int,Int) -> Bool          -- predicate: agent satisfied if ≥40 % neighbours share colour
isHappy g (x,y) =                                            -- g = grid; (x,y) = coordinates
  let me        = g ! x ! y                                  -- colour of current cell (0 = empty)
      neigh     = getNeighbours g (x,y)                      -- list of neighbouring colours
      same      = length (filter (== me) neigh)              -- count of same-colour neighbours
      total     = length neigh                               -- total neighbour count (≤8)
  in total == 0 || fromIntegral same / fromIntegral total >= 0.4 -- isolated cells are “happy” by default

getNeighbours :: Vector (Vector Int) -> (Int,Int) -> [Int]   -- gather Moore neighbourhood values
getNeighbours g (x,y) =                                      -- iterate over i,j offsets (−1..+1) with bounds checking
  [ g ! i ! j                                                -- read neighbour cell
  | i <- [max 0 (x-1) .. min (V.length g     - 1) (x+1)]     -- vertical range clamped to grid
  , j <- [max 0 (y-1) .. min (V.length (g!0) - 1) (y+1)]     -- horizontal range clamped
  , (i,j) /= (x,y) ]                                         -- skip the centre cell itself

happinessScore :: Vector (Vector Int) -> Double              -- global % happy agents (0-100)
happinessScore g =                                           -- compute once per iteration
  let coords = [ (i,j) | i <- [0 .. V.length g-1]            -- enumerate all non-empty cells
                       , j <- [0 .. V.length (g!0)-1]
                       , g ! i ! j /= 0 ]
      happy  = length (filter (isHappy g) coords)            -- count of happy agents
      total  = length coords                                 -- total agents
  in if total == 0 then 0 else fromIntegral happy / fromIntegral total * 100 -- avoid div-by-zero

moveAgent :: Vector (Vector Int) -> (Int,Int) -> IO (Vector (Vector Int)) -- relocate one agent if unhappy
moveAgent g pos@(x,y)
  | isHappy g pos = return g                                 -- already satisfied → grid unchanged
  | otherwise = do                                           -- unhappy path
      let empties = [ (i,j)                                  -- collect coordinates of empty cells
                    | i <- [0 .. V.length g-1]
                    , j <- [0 .. V.length (g!0)-1]
                    , g ! i ! j == 0 ]
      if null empties                                        -- nowhere to move in a full grid
         then return g                                       -- leave as is
         else do                                             -- choose random empty target
           idx <- randomRIO (0, length empties - 1)          -- uniform index
           let (nx,ny) = empties !! idx                      -- destination coordinates
           return $ placeAgent g (x,y) (nx,ny)               -- updated grid with move

placeAgent :: Vector (Vector Int) -> (Int,Int) -> (Int,Int) -> Vector (Vector Int) -- mutate two cells functionally
placeAgent g (x,y) (nx,ny) =
  g // [ (x , (g!x)  // [(y , 0       )])                    -- clear origin
       , (nx, (g!nx) // [(ny, g!x ! y)]) ]                  -- copy colour to destination

simulate :: Vector (Vector Int) -> Int -> IO (Vector (Vector Int)) -- full iteration loop
simulate g 0 = putStrLn ("Final Happiness Score: " ++ show (happinessScore g) ++ "%") >> return g -- base case
simulate g n = do
  let agents = [ (i,j)                                       -- list of all agent coordinates
               | i <- [0 .. V.length g-1]
               , j <- [0 .. V.length (g!0)-1]
               , g ! i ! j /= 0 ]
  g' <- foldM moveAgent g agents                             -- attempt to move everyone (monadic fold)
  putStrLn $ "Iteration " ++ show (21-n)                     -- progress line
         ++ " | Happiness: " ++ show (happinessScore g') ++ "%"
  if g' == g                                                 -- converged when no cell moved
     then return g'
     else simulate g' (n-1)                                  -- recurse with decremented counter
