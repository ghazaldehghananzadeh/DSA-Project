#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "HashTable.hpp"
#include <utility>

// Mutators return false on invalid input and leave the graph unchanged.

class Graph {
public:
    bool addNode(int number);
    bool addEdge(int a, int b, int cost);
    bool updateEdge(int a, int b, int cost);
    bool closeEdge(int a, int b);
    bool openEdge(int a, int b);
    // TODO: declare removeEdge.

    bool hasNode(int number) const;

    void printDfsOrder();
    void printFairMeetingNodes(const DynamicList<int>& participants);

    void setFairMode();
    bool setWeightedMode(double alpha);

private:
    HashTable nodes_;
    DynamicList<int> nodes_data;
    Node* start_ = nullptr;

    double alpha_ = 1.0;     // 1.0 = fair mode
    int graphVersion_ = 0;

    static constexpr double kScoreTolerance = 1e-9;

    void dfs(Node* node);
    void invalidateDijkstraCache();
    void ResetVisited();
    void Dijkstra(int n);
    int FindMin();
    void FindBestCafes(const DynamicList<std::pair<int,double>>& Score);

// TODO: private helpers (visited reset, distance computation).
};

#endif