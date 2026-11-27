#include "Graph.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

void Graph::addAirport(const std::string& code,
                       const std::string& city,
                       const std::string& state) {

    // Prevent duplicate airport vertices.
    if (!hasAirport(code)) {
        airports.emplace(code, Airport(code, city, state));
        adjacencyList[code] = std::vector<Edge>();
    }
}

void Graph::addEdge(const std::string& origin,
                    const std::string& destination,
                    double distance,
                    double cost) {

    // Both airports must exist before adding a flight.
    if (!hasAirport(origin) || !hasAirport(destination)) {
        return;
    }

    // Only add the outgoing flight because the graph is directed.
    adjacencyList[origin].push_back({destination, distance, cost});
}

bool Graph::hasAirport(const std::string& code) const {
    return airports.find(code) != airports.end();
}

int Graph::getAirportCount() const {
    return airports.size();
}

int Graph::getEdgeCount() const {
    int count = 0;

    for (const auto& entry : adjacencyList) {
        count += entry.second.size();
    }

    return count;
}

void Graph::printGraph() const {
    for (const auto& entry : adjacencyList) {
        std::cout << entry.first << ":\n";

        for (const Edge& edge : entry.second) {
            std::cout << "  -> " << edge.destination
                      << " | Distance: " << edge.distance
                      << " | Cost: $" << edge.cost << "\n";
        }
    }
}


bool Graph::loadFromCSV(const std::string& filename) {
    std::ifstream file(filename);

    // Ensure the dataset can be opened.
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << "\n";
        return false;
    }

    std::string line;

    // Skip the column headers.
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);

        std::string origin, destination;
        std::string originCity, originState;
        std::string destinationCity, destinationState;
        std::string distance, cost;

        // Extract the eight columns from the current row.
        std::getline(ss, origin, ',');
        std::getline(ss, destination, ',');
        std::getline(ss, originCity, ',');
        std::getline(ss, originState, ',');
        std::getline(ss, destinationCity, ',');
        std::getline(ss, destinationState, ',');
        std::getline(ss, distance, ',');
        std::getline(ss, cost, ',');

        // Existing airports are automatically skipped.
        addAirport(origin, originCity, originState);
        addAirport(destination, destinationCity, destinationState);

        // Convert numeric strings into edge weights.
        addEdge(origin, destination,
                std::stod(distance), std::stod(cost));
    }

    file.close();
    return true;
}
