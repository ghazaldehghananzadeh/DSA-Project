#include <iostream>
#include <string>
#include <sstream>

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

void printError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
}
int fail(const std::string& message) {
    printError(message);
    return 1;
}

bool restOfLineIsBlank() {
    std::string rest;
    std::getline(std::cin, rest);
    return rest.find_first_not_of(" \t\r") == std::string::npos;
}

bool noMoreArgs(std::istringstream& line) {
    std::string extra;
    return !(line >> extra);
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

    DynamicList<int> participants;

    std::string text;
    while (std::getline(std::cin, text)) {
        std::istringstream line(text);
        std::string command;
        if (!(line >> command)) {
            continue;
        }

        if (command == "exit" && noMoreArgs(line)) {
            break;
        } else if (command == "test" && noMoreArgs(line)) {
            graph.printDfsOrder();
        } else if (command == "join" || command == "left") {
            int node;
            if (!(line >> node) || !noMoreArgs(line)) {
                printError("usage: join|left <node>");
                continue;
            }
            if (command == "join") {
                if (!graph.hasNode(node)) {
                    printError("unknown node");
                    continue;
                }
                participants.pushBack(node);
            } else if (!participants.removeFirstIf([node](int start) { return start == node; })) {
                printError("nobody started at this node");
                continue;
            }
            graph.printFairMeetingNodes(participants);
        } else if (command == "update" || command == "add") {
            int u, v, cost;
            if (!(line >> u >> v >> cost) || !noMoreArgs(line)) {
                printError("usage: update|add <u> <v> <cost>");
                continue;
            }
            bool ok = command == "update" ? graph.updateEdge(u, v, cost):
                graph.addEdge(u, v, cost);
            if (!ok) {
                printError("invalid street");
            }
        } else if (command == "close" || command == "open" || command == "remove") {
            int u, v;
            if (!(line >> u >> v) || !noMoreArgs(line)) {
                printError("usage: close|open|remove <u> <v>");
                continue;
            }
            bool ok = false; //TODO
            if (command == "close") {
                ok = graph.closeEdge(u, v);
            } else if (command == "open") {
                ok = graph.openEdge(u, v);
            }
            if (!ok) {
                printError("invalid street");
            }
        } else if (command == "mode") {
            std::string mode;
            double alpha = 0.0;
            line >> mode;
            if (mode == "fair" && noMoreArgs(line)) {
                graph.setFairMode();
            } else if (mode != "weighted" || !(line >> alpha) || !noMoreArgs(line) || !graph.setWeightedMode(alpha)) {
                printError("invalid mode");
            }
        } else {
            printError("invalid command");
        }
    
    }
    return 0;
}
