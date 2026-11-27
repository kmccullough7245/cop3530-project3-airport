#include "Graph.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <queue>
#include <limits>
#include <functional>
#include <utility>
#include <unordered_set>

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

void Graph::printConnectivity() const {

    struct Connectivity {
        std::string code;
        int inbound;
        int outbound;
        int total;
    };

    std::unordered_map<std::string, int> inboundCounts;
    std::vector<Connectivity> results;

    // Initialize every airport with zero inbound flights.
    for (const auto& entry : airports) {
        inboundCounts[entry.first] = 0;
    }

    // Count incoming flights by examining every directed edge.
    for (const auto& entry : adjacencyList) {
        for (const Edge& edge : entry.second) {
            inboundCounts[edge.destination]++;
        }
    }

    // Calculate inbound, outbound, and total connections.
    for (const auto& entry : airports) {
        std::string code = entry.first;

        int inbound = inboundCounts[code];
        int outbound = adjacencyList.at(code).size();

        results.push_back({
            code,
            inbound,
            outbound,
            inbound + outbound
        });
    }

    // Sort by total connections in descending order.
    // Use airport code to break ties consistently.
    std::sort(results.begin(), results.end(),
        [](const Connectivity& a, const Connectivity& b) {
            if (a.total == b.total) {
                return a.code < b.code;
            }

            return a.total > b.total;
        });

    // Display the connectivity results.
    std::cout << std::left
              << std::setw(12) << "Airport"
              << std::setw(12) << "Inbound"
              << std::setw(12) << "Outbound"
              << std::setw(12) << "Total" << "\n";

    std::cout << std::string(48, '-') << "\n";

    for (const Connectivity& airport : results) {
        std::cout << std::left
                  << std::setw(12) << airport.code
                  << std::setw(12) << airport.inbound
                  << std::setw(12) << airport.outbound
                  << std::setw(12) << airport.total << "\n";
    }
}

SearchResult Graph::dijkstra(const std::string& origin,
                               bool byCost) const {

    SearchResult result;

    // Initially, every airport is considered unreachable.
    for (const auto& entry : airports) {
        result.weights[entry.first] =
            std::numeric_limits<double>::infinity();
    }

    if (!hasAirport(origin)) {
        return result;
    }

    // Store the current weight and corresponding airport code.
    using QueueEntry = std::pair<double, std::string>;

    // A min-heap processes the lowest-weight airport first.
    std::priority_queue<
        QueueEntry,
        std::vector<QueueEntry>,
        std::greater<QueueEntry>
    > pq;

    result.weights[origin] = 0;
    pq.push({0, origin});

    while (!pq.empty()) {

        double currentWeight = pq.top().first;
        std::string current = pq.top().second;
        pq.pop();

        // Skip outdated entries in the priority queue.
        if (currentWeight > result.weights.at(current)) {
            continue;
        }

        for (const Edge& edge : adjacencyList.at(current)) {

            // Select the optimization criterion.
            double edgeWeight = byCost ? edge.cost : edge.distance;

            double newWeight = currentWeight + edgeWeight;

            // Update the route if a better path is discovered.
            if (newWeight < result.weights.at(edge.destination)) {

                result.weights[edge.destination] = newWeight;

                result.previous[edge.destination] = current;
                result.previousEdge[edge.destination] = edge;

                pq.push({newWeight, edge.destination});
            }
        }
    }

    return result;
}

Route Graph::reconstructRoute(
    const std::string& origin,
    const std::string& destination,
    const SearchResult& result) const {

    Route route;

    if (!hasAirport(origin) || !hasAirport(destination)) {
        return route;
    }

    // An infinite weight means the destination is unreachable.
    if (result.weights.at(destination) ==
        std::numeric_limits<double>::infinity()) {
        return route;
    }

    std::string current = destination;

    // Follow predecessors backward from the destination.
    while (current != origin) {

        route.path.push_back(current);

        const Edge& edge = result.previousEdge.at(current);

        route.totalDistance += edge.distance;
        route.totalCost += edge.cost;

        current = result.previous.at(current);
    }

    route.path.push_back(origin);

    // Reverse the path so it starts at the origin.
    std::reverse(route.path.begin(), route.path.end());

    route.found = true;

    return route;
}

Route Graph::findOptimalRoute(
    const std::string& origin,
    const std::string& destination,
    bool byCost) const {

    if (!hasAirport(origin) || !hasAirport(destination)) {
        std::cout << "Invalid airport code.\n";
        return Route();
    }

    SearchResult result = dijkstra(origin, byCost);

    return reconstructRoute(origin, destination, result);
}

void Graph::printRoute(const Route& route) const {

    if (!route.found) {
        std::cout << "No route exists.\n";
        return;
    }

    std::cout << "Path: ";

    for (std::size_t i = 0; i < route.path.size(); i++) {
        std::cout << route.path[i];

        if (i + 1 < route.path.size()) {
            std::cout << " -> ";
        }
    }

    std::cout << "\n";

    std::cout << "Total Distance: "
              << route.totalDistance << " miles\n";

    std::cout << "Total Cost: $"
          << std::fixed << std::setprecision(2)
          << route.totalCost
          << std::defaultfloat << std::setprecision(6)
          << "\n";
}

Route Graph::findFewestStops(
    const std::string& origin,
    const std::string& destination) const {

    if (!hasAirport(origin) || !hasAirport(destination)) {
        std::cout << "Invalid airport code.\n";
        return Route();
    }

    // The origin and destination must be different.
    if (origin == destination) {
        std::cout << "Origin and destination must be different.\n";
        return Route();
    }

    SearchResult result;

    std::queue<std::string> q;
    std::unordered_set<std::string> visited;

    // Initialize all airports as unreachable.
    for (const auto& entry : airports) {
        result.weights[entry.first] =
            std::numeric_limits<double>::infinity();
    }

    q.push(origin);
    visited.insert(origin);
    result.weights[origin] = 0;

    while (!q.empty()) {

        std::string current = q.front();
        q.pop();

        // BFS guarantees the fewest flights to this destination.
        if (current == destination) {
            return reconstructRoute(origin, destination, result);
        }

        for (const Edge& edge : adjacencyList.at(current)) {

            // Only visit each airport once.
            if (visited.find(edge.destination) == visited.end()) {

                visited.insert(edge.destination);

                result.previous[edge.destination] = current;
                result.previousEdge[edge.destination] = edge;

                result.weights[edge.destination] =
                    result.weights.at(current) + 1;

                q.push(edge.destination);
            }
        }
    }

    return Route();
}

void Graph::printRoutesToState(
    const std::string& origin,
    const std::string& state) const {

    if (!hasAirport(origin)) {
        std::cout << "Invalid airport code.\n";
        return;
    }

    // Run Dijkstra once to find all shortest distances.
    SearchResult result = dijkstra(origin, false);

    std::vector<std::string> destinations;

    // Identify reachable airports in the requested state.
    for (const auto& entry : airports) {

        const std::string& code = entry.first;
        const Airport& airport = entry.second;

        // Exclude the origin and airports outside the state.
        if (code == origin || airport.getState() != state) {
            continue;
        }

        // Exclude unreachable airports.
        if (result.weights.at(code) ==
            std::numeric_limits<double>::infinity()) {
            continue;
        }

        destinations.push_back(code);
    }

    if (destinations.empty()) {
        std::cout << "No reachable airports in "
                  << state << ".\n";
        return;
    }

    // Sort destinations alphabetically for consistent output.
    std::sort(destinations.begin(), destinations.end());

    std::cout << "Shortest routes from " << origin
              << " to airports in " << state << ":\n\n";

    // Reuse the results from the single Dijkstra execution.
    for (const std::string& destination : destinations) {

        std::cout << "Destination: " << destination << "\n";

        Route route =
            reconstructRoute(origin, destination, result);

        printRoute(route);

        std::cout << "------------------------------\n";
    }
}
