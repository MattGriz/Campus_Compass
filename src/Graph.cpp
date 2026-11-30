#include "Graph.h"
#include <iostream>
#include <queue>
#include <unordered_set>
#include <climits>
#include <functional>

void Graph::addEdge(int from, int to, int weight) {
    //create edge to add to list
    Edge edge;
    edge.from = from;
    edge.to = to;
    edge.weight = weight;
    adjList[from].push_back(edge);

    //create reverse edge to make the list unidrected
    Edge reverseEdge;
    reverseEdge.from = to;
    reverseEdge.to = from;
    reverseEdge.weight = weight;
    adjList[to].push_back(reverseEdge);
}

void Graph::toggleEdge(int from, int to) {
    for (size_t i = 0; i < adjList[from].size(); i++) {
        if (adjList[from][i].from == from && adjList[from][i].to == to) {
            if (adjList[from][i].isOpen == true) {
                adjList[from][i].isOpen = false;
            } else {
                adjList[from][i].isOpen = true;
            }
        }
    }

    for (size_t i = 0; i < adjList[to].size(); i++) {
        if (adjList[to][i].from == to && adjList[to][i].to == from) {
            if (adjList[to][i].isOpen == true) {
                adjList[to][i].isOpen = false;
            } else {
                adjList[to][i].isOpen = true;
            }
        }
    }
}


void Graph::checkEdgeStatus(int from, int to) {
    //check if starting location exists
    if (adjList.find(from) == adjList.end()) {
        cout << "DNE" << endl;
        return;
    }

    //check edge
    for (size_t i = 0; i < adjList[from].size(); i++) {
        if (adjList[from][i].from == from && adjList[from][i].to == to) {
            if (adjList[from][i].isOpen == true) {
                cout << "open" << endl;
            } else {
                cout << "closed" << endl;
            }
            return;
        }
    }

    cout << "DNE" << endl;
}
//yo im done with this

bool Graph::isConnected(int from, int to) {
    queue<int> q;
    unordered_set<int> s;

    //check if locations actually exist
    if (adjList.find(from) == adjList.end() ||
        adjList.find(to) == adjList.end()) return false;

    //check if they are the same location
    if (from == to) return true;

    //Use BFS search to find any path
    q.push(from);
    s.insert(from);
    while(!q.empty()) {
        for (size_t i = 0; i < adjList[q.front()].size(); i++) {
            //check if it is desired edge
            if (adjList[q.front()][i].to == to && adjList[q.front()][i].isOpen == true) return true;

            //add adjacent edges
            if (adjList[q.front()][i].to != to && s.find(adjList[q.front()][i].to) == s.end() && adjList[q.front()][i].isOpen == true) {
                q.push(adjList[q.front()][i].to);
                s.insert(adjList[q.front()][i].to);
            } 
        }
        
        q.pop();    
    }

    return false;
}

unordered_map<int, int> Graph::dijkstraSearch(int start, unordered_map<int, int>& predecessors) {
    unordered_map<int, int> distances;
    predecessors.clear();

    //check to see if start exists
    if (adjList.find(start) == adjList.end()) return distances;

    // initialize all known vertices to "infinity"
    for (const auto& pair : adjList) {
        distances[pair.first] = INT_MAX;
    }

    // min-heap: {distance, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    // distance to start is 0
    distances[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int currentDist = pq.top().first;
        int currentNode = pq.top().second;
        pq.pop();

        // skip outdated entries
        if (currentDist > distances[currentNode]) {
            continue;
        }

        // explore neighbors
        for (size_t i = 0; i < adjList[currentNode].size(); i++) {
            const Edge& edge = adjList[currentNode][i];

            // only travel on open edges
            if (!edge.isOpen) {
                continue;
            }

            int neighbor = edge.to;
            int newDist = currentDist + edge.weight;

            // if better path update it
            if (newDist < distances[neighbor]) {
                distances[neighbor] = newDist;
                predecessors[neighbor] = currentNode;
                pq.push({newDist, neighbor});
            }
        }
    }

    return distances;
}

int Graph::studentZone(int start, const vector<int>& locations) {
    unordered_map<int, int> predecessors;
    unordered_map<int, int> distances;
    unordered_set<int> zoneVertices;

    //run dijkstras
    distances = dijkstraSearch(start, predecessors);

    //check if starting location exists
    if (distances.empty()) return -1;

    //add starting location
    zoneVertices.insert(start);

    //reconstruct shortest paths
    for (int location : locations) {
        //skip unreachable classes
        if (distances.find(location) == distances.end() || distances[location] == INT_MAX) continue;

        //work backwards through the predecessors
        int current = location;
        while (current != start) {
            zoneVertices.insert(current);
            current = predecessors.at(current);
        }
    }

    //initialize Prim's algorithm
    unordered_set<int> visited;
    priority_queue<pair<int, int>, vector<pair<int, int>>,greater<pair<int, int>>> pq;

    int totalCost = 0;
    pq.push({0, start});

    //find minimum spanning tree of subgraph
    while (!pq.empty()) {
        int weight = pq.top().first;
        int current = pq.top().second;
        pq.pop();

        //skip visited vertices
        if (visited.find(current) != visited.end()) continue;

        //add vertex and edge weight to MST
        visited.insert(current);
        totalCost += weight;

        //explore neighboring edges
        for (const Edge& edge : adjList[current]) {
            //only use open edges within the subgraph
            if (edge.isOpen == true && zoneVertices.find(edge.to) != zoneVertices.end() && visited.find(edge.to) == visited.end()) {
                pq.push({edge.weight, edge.to});
            }
        }
    }

    return totalCost;
}