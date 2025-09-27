-- UGUR ERKAN BOL   Number: 150210074
-- BLG458E HW3: Shortest Path   |   Date: 07.06.2025

{-# LANGUAGE OverloadedStrings #-}

-- Import libraries for input/output and data structures
import System.Environment (getArgs)            -- for fetching command-line arguments
import System.IO           (hPutStrLn, stderr) -- for printing error messages to stderr
import qualified Data.Map.Strict as Map       -- Map: efficient key→value storage for adjacency lists
import qualified Data.Sequence   as Seq       -- Sequence: used as FIFO queue in BFS
import qualified Data.Set        as Set       -- Set: track visited nodes to avoid cycles
import Data.Maybe          (fromMaybe)        -- provide default values when lookups fail
import Data.List           (intercalate)      -- concatenate list of strings with a separator

-- | loadEdges
-- Reads each non-empty line of freebase.tsv, splits by whitespace,
-- and constructs a list of directed edges (source → target).
-- We ignore middle tokens like the predicate label.
loadEdges :: FilePath -> IO [(String, String)]
loadEdges path = do
  content <- readFile path                        -- read entire file as a single string
  let rows = filter (not . null) (lines content)  -- remove blank lines
  -- for each row, split by spaces and extract first (subject) and last (object)
  return [ let ws = words ln in (head ws, last ws)
         | ln <- rows ]

-- | buildGraph
-- Takes a list of directed edges and accumulates them into an adjacency map.
-- Uses Map.insertWith (++) to append new neighbors to existing lists.
buildGraph :: [(String, String)] -> Map.Map String [String]
buildGraph edges =
  foldr
    (\(u,v) m ->
       -- insert edge u→v: if u exists, append v; else create new list [v]
       Map.insertWith (++) u [v] m)
    Map.empty
    edges

-- | loadNames
-- Parses mid2name.tsv: each line "MID<TAB>Name".
-- Builds a Map MID→Name, keeping the first Name encountered for duplicate MIDs.
loadNames :: FilePath -> IO (Map.Map String String)
loadNames path = do
  content <- readFile path                         -- read all lines
  let rows = filter (not . null) (lines content)
      parseLine ln = case break (=='\t') ln of
        (m, '\t':n) -> (m,n)                      -- split on first tab
        _            -> error $ "Bad line: " ++ show ln
  -- fromListWith (\_ old -> old) keeps the first entry when duplicates arise
  return $ Map.fromListWith (\_ old -> old) (map parseLine rows)

-- | bfs
-- Breadth-first search on a directed graph represented by a Map.
-- Returns Just path (list of MIDs from start to goal, inclusive) or Nothing if unreachable.
bfs :: Map.Map String [String] -> String -> String -> Maybe [String]
bfs graph start goal = go Set.empty (Seq.singleton (start,[start]))
  where
    go _ Seq.Empty = Nothing  -- if queue is empty, no path exists
    go visited queue =
      case Seq.viewl queue of                 -- viewl lets us pattern-match on the front of the queue
        (node, path) Seq.:< rest
          | node == goal -> Just path         -- found the goal, return the accumulated path
          | node `Set.member` visited ->
              -- skip this node if already visited to prevent infinite loops
              go visited rest
          | otherwise ->                       -- expand this node’s neighbors
              let visited'   = Set.insert node visited
                  neighbors  = Map.findWithDefault [] node graph
                  -- for each neighbor not yet visited, extend the path
                  extensions = [ (n, path ++ [n])
                               | n <- neighbors
                               , not (Set.member n visited') ]
                  newQueue   = rest Seq.>< Seq.fromList extensions
              in go visited' newQueue          -- recurse with updated visited set and queue

-- | main
-- Entry point: parse arguments, load data, invoke BFS, print results.
main :: IO ()
main = do
  args <- getArgs
  case args of
    [src, tgt] -> do
      -- load the directed edges and name map from provided TSV files
      edges <- loadEdges     "freebase.tsv"
      names <- loadNames     "mid2name.tsv"
      let graph = buildGraph edges               -- build adjacency list representation
          -- helper to look up human-readable names, defaulting to MID itself
          label m = Map.findWithDefault m m names
      case bfs graph src tgt of                 -- search for the shortest path
        Just path -> do
          -- map each MID to its name, then join with " -> "
          let namedPath = map label path
          -- distance is number of edges: path length - 1
          putStrLn $ "Shortest distance: " ++ show (length namedPath - 1)
          putStrLn $ "Full path: " ++ intercalate " -> " namedPath
        Nothing ->
          -- no path found: report using raw MIDs
          putStrLn $ "No connection between " ++ src ++ " and " ++ tgt
    _ ->
      -- incorrect usage: guide user to proper command-line format
      hPutStrLn stderr "Usage: pathfinder <sourceMID> <targetMID>"
