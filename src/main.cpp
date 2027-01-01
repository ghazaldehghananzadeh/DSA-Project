#include <iostream>
#include <string>

#include "Graph.hpp"

// Input:
//   <node count> <edge count>
//   <node numbers>
//   <u> <v> <cost>        (one line per street)
//
// Commands: test | join <node> | left <node> |
//           update <u> <v> <cost> | close <u> <v> | open <u> <v> |
//           add <u> <v> <cost> | remove <u> <v> |
//           mode fair | mode weighted <a> | exit
//
// Do not print prompt characters.

int fail(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    return 1;
}

bool restOfLineIsBlank() {
    std::string rest;
    std::getline(std::cin, rest);
    return rest.find_first_not_of(" \t\r") == std::string::npos;
}


int main() {
    int nodeCount = 0;
    int edgeCount = 0;
    if (!(std::cin >> nodeCount >> edgeCount) || nodeCount < 0 || edgeCount < 0
        || !restOfLineIsBlank()) {
        return fail("invalid node/edge count");
    }

    Graph graph;

    for (int i = 0; i < nodeCount; ++i) {
        int number;
        if (!(std::cin >> number) || !graph.addNode(number)) {
            return fail("invalid or duplicate node number");
        }
    }
    if (nodeCount > 0 && !restOfLineIsBlank()) {
        return fail("extra data after node numbers");
    }

    for (int i = 0; i < edgeCount; ++i) {
        int a, b, cost;
        if (!(std::cin >> a >> b >> cost) || !restOfLineIsBlank()
            || !graph.addEdge(a, b, cost)) {
            return fail("invalid street");
        }
    }


    // TODO: participant list (DynamicList<int>).

    std::string command;
    while (std::cin >> command) {
        if (command == "exit") {
            break;
        } else if (command == "test") {
            graph.printDfsOrder();
        } else if (command == "join") {
            int node;
            std::cin >> node;
            // TODO: validate, update participants, print result.
        } else if (command == "left") {
            int node;
            std::cin >> node;
            // TODO: validate, remove one occurrence, print result.
        } else if (command == "update") {
            int u = 0, v = 0, cost = 0;
            std::cin >> u >> v >> cost;
            // TODO: validate parsing; on success print result.
            graph.updateEdge(u, v, cost);
        } else if (command == "close") {
            int u = 0, v = 0;
            std::cin >> u >> v;
            // TODO
            graph.closeEdge(u, v);
        } else if (command == "open") {
            int u = 0, v = 0;
            std::cin >> u >> v;
            // TODO
            graph.openEdge(u, v);
        } else if (command == "mode") {
            std::string mode;
            std::cin >> mode;
            if (mode == "fair") {
                graph.setFairMode();
                // TODO: print result
            } else if (mode == "weighted") {
                double alpha = 0.0;
                std::cin >> alpha;
                // TODO: validate parsing; on success print result.
                graph.setWeightedMode(alpha);
            } else {
                /* TODO: add, remove, unknown command */
            }
        }
    }
    return 0;
}
