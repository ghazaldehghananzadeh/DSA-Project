#include "Graph.hpp"
#include <iostream>

bool Graph::addNode(int number) {
    // TODO: first node becomes start_; reject duplicates.
    if(start_==nullptr) {
        Node* start=new Node(number);
        start_=start;
        nodes_.insert(start);
        return true;
    }
    else if(nodes_.find(number)==nullptr) {
        Node* NewNode=new Node(number);
        nodes_.insert(NewNode);
        return true;
    }
    return false;
}

bool Graph::addEdge(int a, int b, int cost) {
    // TODO: validate input; store in both directions.
    if(a==b) return false;
    Node* first=nodes_.find(a);
    Node* second=nodes_.find(b);
    if(first!=nullptr && second!=nullptr && cost>=0) {
        auto* cur=first->edges.head();
        while (cur!=nullptr)
        {
            if(cur->value.target==second) {
                return false;
            }
            cur=cur->next;
        }
        Edge a_to_b={second,cost};
        Edge b_to_a={first,cost};
        first->edges.pushBack(a_to_b);
        second->edges.pushBack(b_to_a);
        return true;
    }
    return false;
}

bool Graph::updateEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: keep open/closed state; invalidate cache on real change.
    return false;
}

bool Graph::closeEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::openEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::hasNode(int number) const {
    // TODO
    if(nodes_.find(number)==nullptr)
        return false;
    return true;
}

void Graph::ResetVisited(Node* node) {
    node->visited=false;
    auto cur=node->edges.head();
    while (cur!=nullptr)
    {
        if(cur->value.target->visited) ResetVisited(cur->value.target);
        cur = cur->next;
    }
    
}

void Graph::printDfsOrder() {
    // TODO: space-separated, one line; open edges only; independent runs.
    if(start_==nullptr) {
        std::cout << std::endl;
        return;
    }
    dfs(start_);
    ResetVisited(start_);
}

int Graph::Dijkstra(int n, Node* node) {
    return 0;
}

void Graph::printFairMeetingNodes(const DynamicList<int>& /*participants*/) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode() {
    // TODO
    this->alpha_=1;
}

bool Graph::setWeightedMode(double alpha) {
    // TODO: alpha must be in [0, 1].
    if(alpha>=0 && alpha<=1) {
        this->alpha_=alpha;
        return true;
    }
    return false;
}

void Graph::invalidateDijkstraCache() {
    // TODO: bump graphVersion_; stale caches are detected lazily.
}

void Graph::dfs(Node* node) {
    // TODO: skip closed edges; reset visited afterwards.
    node->visited=true;
    std::cout << node->number << " ";
    auto cur=node->edges.head();
    while (cur!=nullptr)
    {
        if(!cur->value.target->visited && !cur->value.closed) dfs(cur->value.target);
        cur=cur->next;
    } 
}