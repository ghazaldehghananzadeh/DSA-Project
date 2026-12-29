#include "Graph.hpp"
#include <iostream>
#include <algorithm>
#include <climits>

bool Graph::addNode(int number) {
    // TODO: first node becomes start_; reject duplicates.
    if(start_==nullptr) {
        Node* start=new Node(number);
        start_=start;
        nodes_.insert(start);
        nodes_data.pushBack(number);
        this->graphVersion_++;
        return true;
    }
    else if(nodes_.find(number)==nullptr) {
        Node* NewNode=new Node(number);
        nodes_.insert(NewNode);
        nodes_data.pushBack(number);
        this->graphVersion_++;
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
        this->graphVersion_++;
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

void Graph::ResetVisited() {
    if(nodes_data.isEmpty()) return;
    auto node=nodes_data.head();
    auto cur=this->nodes_.find(node->value);
    cur->visited=false;
    for(int i=1; i<nodes_data.size(); i++) {
        node=node->next;
        cur=this->nodes_.find(node->value);
        cur->visited=false;
    }
    
}

void Graph::printDfsOrder() {
    // TODO: space-separated, one line; open edges only; independent runs.
    ResetVisited();
    if(start_==nullptr) {
        std::cout << std::endl;
        return;
    }
    dfs(start_);
    std::cout << std::endl;
    ResetVisited();
}

int Graph::FindMin() {
    auto min=nodes_.find(nodes_data.head()->value);
    auto cur=nodes_data.head();
    for(int i=1; i<nodes_data.size(); i++) {
        cur=cur->next;
        auto node=nodes_.find(cur->value);
        if(min->visited || (!node->visited && node->distance < min->distance)) min=node;
    }
    if(!min->visited && min->distance!=INT_MAX) {
        min->visited=true;
        return min->number;
    }
    else return -1;
}

void Graph::Dijkstra(int n) {
    Node* Search=nodes_.find(n);
    if(nodes_data.isEmpty() || Search==nullptr) return;
    Search->dijkstraResults.clear();
    auto cur=this->nodes_data.head();
    if(cur->value!=n) {
        nodes_.find(cur->value)->distance=INT_MAX;
    }
    else {
        nodes_.find(cur->value)->distance=0;
    }
    nodes_.find(cur->value)->visited=false;
    for(int i=1; i<nodes_data.size(); i++) {
        cur=cur->next;
        if(cur->value!=n) {
            nodes_.find(cur->value)->distance=INT_MAX;
        }
        else {
            nodes_.find(cur->value)->distance=0;
        }
        nodes_.find(cur->value)->visited=false;
    }
    int min=FindMin();
    auto MinNode=nodes_.find(min);
    while (min!=-1)
    {
        auto neighbor=MinNode->edges.head();
        while (neighbor!=nullptr)
        {
            if(!neighbor->value.closed && !neighbor->value.target->visited && 
                MinNode->distance+neighbor->value.cost < neighbor->value.target->distance) {
                neighbor->value.target->distance = MinNode->distance+neighbor->value.cost;
            }
            neighbor=neighbor->next;
        }
        Search->dijkstraResults.pushBack({min,MinNode->distance});
        min=FindMin();
        if(min!=-1) {
            MinNode=nodes_.find(min);
        }
    }
    cur=nodes_data.head();
    for(int i=0; i<nodes_data.size(); i++) {
        auto node=nodes_.find(cur->value);
        if(!node->visited) {
            node->distance=INT_MAX;
            Search->dijkstraResults.pushBack({node->number,node->distance});
        }
        cur=cur->next;
    }
    Search->dijkstraCacheVersion=this->graphVersion_;
    ResetVisited();
}

double AverageDistance(const DynamicList<int>& distances) {
    if(distances.isEmpty()) return 0;
    auto cur=distances.head();
    if(cur->value==INT_MAX) return INT_MAX;
    double sum=cur->value;
    for(int i=1; i<distances.size(); i++) {
        cur=cur->next;
        if(cur->value==INT_MAX) return INT_MAX;
        sum+=cur->value;
    }
    return sum/distances.size();
}

double FairScore(const DynamicList<int>& distances) {
    if(distances.isEmpty() || distances.size()==1) return 0;
    auto cur=distances.head(); 
    double sum=0;
    for(int i=0; i<distances.size()-1; i++) {
        auto next=cur->next;
        if(cur->value==INT_MAX) return INT_MAX;
        for(int j=i+1; j<distances.size(); j++) {
            if(next->value==INT_MAX) return INT_MAX;
            double dis=cur->value-next->value;
            if(dis<0) dis=dis*(-1);
            sum+=dis;
            next=next->next;
        }
        cur=cur->next;
    }
    int n=distances.size();
    return sum/(n*(n-1)/2);
}

double myabs(double a) {
    if(a<0) return -a;
    return a;
}

void Graph::FindBestCafes(const DynamicList<std::pair<int,double>>& Score) {
    DynamicList<std::pair<int,double>> MinScores;
    auto min=Score.head();
    auto cur=Score.head();
    for(int i=0; i<Score.size(); i++) {
        if(cur->value.second < min->value.second) {
            min=cur;
        }
        cur=cur->next;
    }
    cur=Score.head();
    for(int i=0; i<Score.size(); i++) {
        if(myabs(cur->value.second - min->value.second)<=this->kScoreTolerance) {
            MinScores.pushBack(cur->value);
        }
        cur=cur->next;
    }
    cur=MinScores.head();
    int* Bests=new int[MinScores.size()];
    for(int i=0; i<MinScores.size(); i++) {
        Bests[i]=cur->value.first;
        cur=cur->next;
    }
    std::sort(Bests, Bests+MinScores.size());
    for(int i=0; i<MinScores.size(); i++) {
        std::cout << Bests[i] << " ";
    }
    std::cout << std::endl;
    delete[] Bests;
}

void Graph::printFairMeetingNodes(const DynamicList<int>& participants) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
    if(participants.isEmpty() || nodes_data.isEmpty()) {
        std::cout << "None" << std::endl;
        return;
    }
    DynamicList<std::pair<int,double>> Scores; //(CafeNum,Score)
    auto Cafe=nodes_data.head();
    Node* cur=nodes_.find(Cafe->value);
    for(int i=0; i<nodes_data.size(); i++) {
        if(cur->dijkstraCacheVersion!=this->graphVersion_) Dijkstra(cur->number);
        DynamicList<int> distances;
        auto person=participants.head();
        for(int j=0; j<participants.size(); j++) {
            if(!this->hasNode(person->value)) {
                std::cout << "None" << std::endl;
                return;
            }
            auto NextCafe=cur->dijkstraResults.head();
            for(int k=0; k<cur->dijkstraResults.size(); k++) {
                if(person->value==NextCafe->value.destination) distances.pushBack(NextCafe->value.distance);
                NextCafe=NextCafe->next;
            }
            person=person->next;
        }
        double Avg=AverageDistance(distances);
        double Fair=FairScore(distances);
        if(Avg!=INT_MAX) {
            double Score=this->alpha_*Fair+(1-this->alpha_)*Avg;
            Scores.pushBack({Cafe->value,Score});
        }
        Cafe=Cafe->next;
        if(Cafe!=nullptr)
            cur=nodes_.find(Cafe->value);
    }
    if(Scores.isEmpty()) {
        std::cout << "None" << std::endl;
        return;
    }
    FindBestCafes(Scores);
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