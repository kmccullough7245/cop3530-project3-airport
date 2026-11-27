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

class Graph {
private:
    std::unordered_map<std::string, Airport> airports;
    std::unordered_map<std::string, std::vector<Edge>> adjacencyList;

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

    void printGraph() const;

    bool loadFromCSV(const std::string& filename);
};

#endif
