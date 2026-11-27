#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include "Airport.hpp"

// Represents a directed flight between two airports.
struct Edge {
    std::string destination;
    double distance;
    double cost;
};

// Stores the information needed to reconstruct a route.
struct Route {
    std::vector<std::string> path;
    double totalDistance = 0;
    double totalCost = 0;
    bool found = false;
};

// Stores search weights and predecessors for reconstructing routes.
struct SearchResult {
    std::unordered_map<std::string, double> weights;
    std::unordered_map<std::string, std::string> previous;
    std::unordered_map<std::string, Edge> previousEdge;
};


class Graph {
private:
    std::unordered_map<std::string, Airport> airports;
    std::unordered_map<std::string, std::vector<Edge>> adjacencyList;
    SearchResult dijkstra(const std::string& origin, bool byCost) const;

    Route reconstructRoute(const std::string& origin, const std::string& destination, const SearchResult& result) const;

public:
    void addAirport(const std::string& code,
                    const std::string& city,
                    const std::string& state);

    void addEdge(const std::string& origin,
                 const std::string& destination,
                 double distance,
                 double cost);

    bool hasAirport(const std::string& code) const;

    int getAirportCount() const;
    int getEdgeCount() const;

    bool loadFromCSV(const std::string& filename);

    void printConnectivity() const;

    Route findOptimalRoute(const std::string& origin, const std::string& destination, bool byCost) const;
    void printRoute(const Route& route) const;

    Route findFewestStops(const std::string& origin, const std::string& destination) const;

    void printRoutesToState(const std::string& origin, const std::string& state) const;
};

#endif
