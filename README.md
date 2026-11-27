# Airport Route Planner

**COP 3530 — Data Structures and Algorithms | Fall 2026**

## Project Overview

This project implements an airport route planning application in C++ using a weighted directed graph. Airports are represented as vertices, and flights are represented as directed edges containing distance and cost information.

The graph is constructed from the provided `airports.csv` dataset, containing 166 unique airports and 384 directed flights.

## Features

- **Airport Connectivity Analysis:** Calculates inbound, outbound, and total connections for each airport and ranks airports by total connectivity.
- **Shortest Route:** Uses Dijkstra's algorithm to minimize total travel distance.
- **Cheapest Route:** Uses Dijkstra's algorithm to minimize total travel cost.
- **Fewest Stops:** Uses Breadth-First Search (BFS) to minimize the number of intermediate airports.
- **Destination State Search:** Finds the shortest routes to all reachable airports within a specified state using a single execution of Dijkstra's algorithm.
- **Input Validation:** Handles invalid airport codes, unreachable destinations, lowercase inputs, and invalid menu selections.

## Data Structures and Algorithms

| Data Structure | Purpose |
|---|---|
| Weighted directed graph | Represents the airport network |
| Adjacency list | Stores outgoing flights |
| Unordered map | Provides efficient airport and route information lookup |
| Priority queue | Supports Dijkstra's algorithm |
| Queue | Supports Breadth-First Search |
| Unordered set | Tracks visited airports during BFS |
| Vector | Stores edges, reconstructed paths, and connectivity results |

## Project Structure

| File | Description |
|---|---|
| `Airport.hpp` | Airport class declaration |
| `Airport.cpp` | Airport class implementation |
| `Graph.hpp` | Graph class and supporting structures |
| `Graph.cpp` | Graph construction and search algorithms |
| `main.cpp` | Interactive menu and input handling |
| `airports.csv` | Airport and flight dataset |
| `.gitignore` | Excludes compiled executables and unnecessary files |

## Compilation

Compile the application using a C++17-compatible compiler:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Airport.cpp Graph.cpp -o airport_planner
```

## Execution

Run the application from the project directory:

```bash
./airport_planner
```

## Example Results

Searching for routes from JFK to MIA produces:

| Optimization | Route | Distance | Cost |
|---|---|---:|---:|
| Shortest | JFK → TPA → MIA | 1,209 miles | $302.00 |
| Cheapest | JFK → ORD → MIA | 1,937 miles | $186.00 |
| Fewest Stops | JFK → ATL → MIA | 1,355 miles | $491.00 |

These results demonstrate how different optimization criteria can produce different routes within the same airport network.

## Author

Katelyn McCullough  
Florida Polytechnic University  
COP 3530 — Data Structures and Algorithms  
Fall 2026