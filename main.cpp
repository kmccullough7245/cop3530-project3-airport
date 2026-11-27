#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>
#include "Graph.hpp"

// Normalize input so lowercase airport and state codes work.
void toUpperCase(std::string& input) {
    std::transform(input.begin(), input.end(), input.begin(),
        [](unsigned char c) {
            return std::toupper(c);
        });
}

void printMenu() {
    std::cout << "\n========================================\n";
    std::cout << "          AIRPORT ROUTE PLANNER\n";
    std::cout << "========================================\n";
    std::cout << "1. Airport connectivity analysis\n";
    std::cout << "2. Shortest route by distance\n";
    std::cout << "3. Cheapest route by cost\n";
    std::cout << "4. Route with fewest stops\n";
    std::cout << "5. Shortest routes to destination state\n";
    std::cout << "0. Exit\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Enter your choice: ";
}

int main() {
    Graph graph;

    if (!graph.loadFromCSV("airports.csv")) {
        return 1;
    }

    std::cout << "Dataset loaded successfully!\n";
    std::cout << "Airports: " << graph.getAirportCount() << "\n";
    std::cout << "Flights: " << graph.getEdgeCount() << "\n";

    int choice;

    while (true) {

        printMenu();

        // Recover from non-numeric menu input.
        if (!(std::cin >> choice)) {

            if (std::cin.eof()) {
                break;
            }

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Invalid choice. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "\nThank you for using the route planner!\n";
            break;
        }

        switch (choice) {

            case 1: {
                std::cout << "\nAirport Connectivity Analysis\n\n";

                graph.printConnectivity();

                break;
            }

            case 2:
            case 3:
            case 4: {

                std::string origin;
                std::string destination;

                std::cout << "\nEnter origin airport: ";
                if (!(std::cin >> origin)) {
                    return 0;
                }

                std::cout << "Enter destination airport: ";
                if (!(std::cin >> destination)) {
                    return 0;
                }

                toUpperCase(origin);
                toUpperCase(destination);

                // Validate input before running a graph algorithm.
                if (!graph.hasAirport(origin) ||
                    !graph.hasAirport(destination)) {

                    std::cout << "Invalid airport code.\n";
                    break;
                }

                Route route;

                if (choice == 2) {

                    std::cout << "\nShortest Route\n";

                    route = graph.findOptimalRoute(
                        origin, destination, false
                    );

                } else if (choice == 3) {

                    std::cout << "\nCheapest Route\n";

                    route = graph.findOptimalRoute(
                        origin, destination, true
                    );

                } else {

                    if (origin == destination) {
                        std::cout << "Origin and destination "
                                  << "must be different.\n";
                        break;
                    }

                    std::cout << "\nRoute with Fewest Stops\n";

                    route = graph.findFewestStops(
                        origin, destination
                    );
                }

                std::cout << "------------------------------\n";

                graph.printRoute(route);

                if (choice == 4 && route.found) {
                    std::cout << "Number of Stops: "
                              << route.path.size() - 2 << "\n";
                }

                break;
            }

            case 5: {

                std::string origin;
                std::string state;

                std::cout << "\nEnter origin airport: ";
                if (!(std::cin >> origin)) {
                    return 0;
                }

                std::cout << "Enter destination state: ";
                if (!(std::cin >> state)) {
                    return 0;
                }

                toUpperCase(origin);
                toUpperCase(state);

                std::cout << "\n";

                graph.printRoutesToState(origin, state);

                break;
            }

            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
