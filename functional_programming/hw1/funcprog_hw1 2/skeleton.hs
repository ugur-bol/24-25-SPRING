{-# OPTIONS_GHC -Wno-unrecognised-pragmas #-}
{-# HLINT ignore "Use camelCase" #-}
import GHC.Exts.Heap (IndexTable(it_back_edge), GenClosure (n_args))
import Data.List
import Data.Ord
import Data.Bits (xor)  -- xor is used to decide orientation in Hilbert curve rotation logic

-- Type aliases

type Point = (Float,Float) -- 3D point locations
type Line = (Point, Point, Float) -- Two points for a line and the width
type Triangle = (Point, Point, Point) --To save STL files

-- Helper functions for STL generation

sortClockwise :: [Point] -> [Point]
sortClockwise ps = sortBy (flip $ comparing (angle c)) ps
  where
    c = (avg (map fst ps), avg (map snd ps)) -- find center
    avg xs = sum xs / fromIntegral (length xs)
    angle (cx, cy) (x, y) = atan2 (y - cy) (x - cx)

create_triangles_from_rectangle :: [Point] -> [Triangle]
create_triangles_from_rectangle corners = [tri1, tri2, tri3, tri4]
    where
        ([x1,x2,x3,x4], [y1,y2,y3,y4]) = unzip(sortClockwise corners)
        middle_point = ((x1+x2+x3+x4) /4, (y1+y2+y3+y4)/4)
        tri1 = ((x1,y1), middle_point, (x2,y2))
        tri2 = ((x2,y2), middle_point, (x3,y3))
        tri3 = ((x3,y3), middle_point, (x4,y4))
        tri4 = ((x4,y4), middle_point, (x1,y1))

-- this version correctly uses ((x1,y1), (x2,y2), width) instead of the old incorrect pattern
get_rectangle_corners :: Line -> [(Float,Float)]
get_rectangle_corners ((x1,y1), (x2,y2), width) = [(x1 + hwx, y1 + hwy), (x1 - hwx, y1 - hwy), (x2 - hwx, y2 - hwy), (x2 + hwx, y2 + hwy)]
    where
        length = sqrt((x2 - x1)*(x2 - x1) + (y2 - y1)*(y2 - y1)) -- Euclidean distance between the two points
        nx = -(y2 - y1) / length -- perpendicular vector component
        ny = (x2 - x1) / length
        hwx = nx * width / 2 -- half-width offset along normal
        hwy = ny * width / 2 

linelist_to_rects :: [Line] -> [Triangle]
linelist_to_rects line_list = concat [create_triangles_from_rectangle (get_rectangle_corners line) | line <- line_list]

createTriangleDef :: Triangle -> String
createTriangleDef ((x1,y1),(x2,y2),(x3,y3)) = "  facet\n" ++
                                               "    outer loop\n" ++
                                               "      vertex " ++ show x1 ++ " " ++ show y1 ++ " 0 \n" ++
                                               "      vertex " ++ show x2 ++ " " ++ show y2 ++ " 0 \n" ++
                                               "      vertex " ++ show x3 ++ " " ++ show y3 ++ " 0 \n" ++
                                               "    endloop\n" ++
                                               "  endfacet\n"                            

createObjectModelString :: [Triangle] -> String 
createObjectModelString n = "solid Object01\n" ++ concatMap createTriangleDef n ++ "endsolid Object01"

writeObjModel :: [Triangle] -> String -> IO ()
writeObjModel x filename = writeFile filename (createObjectModelString x)

-- Hilbert curve generation

type IntPoint = (Int, Int)

rot :: Int -> IntPoint -> Int -> Int -> IntPoint
rot n (x,y) rx ry = if ry == 0
  then if rx == 1
    then (n - 1 - y, n - 1 - x)
    else (y, x)
  else (x, y)

fromD :: Int -> Int -> IntPoint
fromD n d = go 0 0 1 d
  where
    go x y s t
      | s >= n = (x, y)
      | otherwise =
          let rx = (t `div` 2) `mod` 2  -- determine the rotation direction
              ry = (t `xor` rx) `mod` 2  -- xor is used here to preserve Hilbert curve continuity
              (x', y') = rot s (x, y) rx ry
              x'' = x' + s * rx
              y'' = y' + s * ry
          in go x'' y'' (s * 2) (t `div` 4)

scalePoint :: Float -> IntPoint -> Point
scalePoint scale (x, y) = (scale * fromIntegral x, scale * fromIntegral y)

hilbertcurve :: Integer -> [Line]
hilbertcurve order = zipWith toLine pts (tail pts)
  where
    -- n is the grid size in one dimension (e.g. 2^order)
    n = 2 ^ order
    dMax = n * n
    scale = 10.0 / fromIntegral (n - 1)  -- normalize grid to fit a ~10x10 square
    pts = map (scalePoint scale . fromD n) [0..dMax - 1]  -- generate all points of the curve
    toLine a b = (a, b, 0.05)  -- fixed thickness, can be tuned for visual clarity

main :: IO ()
main = writeObjModel (linelist_to_rects (hilbertcurve 5)) "hilbert.stl"




    

    


    
