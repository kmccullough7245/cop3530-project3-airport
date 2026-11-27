#include <iostream>
#include "Graph.hpp"

int main() {
    Graph graph;

    if (!graph.loadFromCSV("airports.csv")) {
        return 1;
    }

    std::cout << "Dataset loaded successfully!\n\n";

    std::cout << "Total Airports: "
              << graph.getAirportCount() << "\n";

    std::cout << "Total Flights: "
              << graph.getEdgeCount() << "\n";

    return 0;
}
