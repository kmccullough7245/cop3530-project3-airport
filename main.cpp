
#include <iostream>
#include "Graph.hpp"

int main() {
    Graph graph;

    if (!graph.loadFromCSV("airports.csv")) {
        return 1;
    }

    std::cout << "Dataset loaded successfully!\n";
    std::cout << "Total Airports: "
              << graph.getAirportCount() << "\n";
    std::cout << "Total Flights: "
              << graph.getEdgeCount() << "\n";

    std::string origin;
    std::string destination;

    std::cout << "\nEnter origin airport: ";
    std::cin >> origin;

    std::cout << "Enter destination airport: ";
    std::cin >> destination;

    if (!graph.hasAirport(origin) ||
        !graph.hasAirport(destination)) {
        std::cout << "Invalid airport code.\n";
        return 1;
    }

    std::cout << "\nShortest Route\n";
    std::cout << "------------------------------\n";

    Route shortest =
        graph.findOptimalRoute(origin, destination, false);

    graph.printRoute(shortest);

    std::cout << "\nCheapest Route\n";
    std::cout << "------------------------------\n";

    Route cheapest =
        graph.findOptimalRoute(origin, destination, true);

    graph.printRoute(cheapest);

    std::cout << "\nRoute with Fewest Stops\n";
    std::cout << "------------------------------\n";

    Route fewestStops =
        graph.findFewestStops(origin, destination);

    graph.printRoute(fewestStops);

    if (fewestStops.found) {
        std::cout << "Number of Stops: "
                << fewestStops.path.size() - 2 << "\n";
    }

    return 0;
}
