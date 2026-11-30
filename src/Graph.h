#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// The edge values that go in the list
struct Edge {
    int from = 0;
    int to = 0;
    int weight = 0;
    bool isOpen = true;
};

//graph strcuture
class Graph {
    private:
        unordered_map<int, vector<Edge>> adjList;

    public:
        Graph() = default;
        void addEdge(int from, int to, int weight);
        bool isConnected(int from, int to);
        void toggleEdge(int from, int to);
        void checkEdgeStatus(int from, int to);
        unordered_map<int, int> dijkstraSearch(int start, unordered_map<int, int>& predecessors);
        int studentZone(int start, const vector<int>& locations);
};