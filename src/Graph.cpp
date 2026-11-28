#pragma once
#include "Graph.h"
#include <iostream>
#include <queue>
#include <unordered_set>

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
    for (int i = 0; i < adjList[from].size(); i++) {
        if (adjList[from][i].from == from && adjList[from][i].to == to) {
            if (adjList[from][i].isOpen == true) {
                adjList[from][i].isOpen = false;
            } else {
                adjList[from][i].isOpen = true;
            }
        }
    }

    for (int i = 0; i < adjList[to].size(); i++) {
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
    for (int i = 0; i < adjList[from].size(); i++) {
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
//yo im done with ts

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
        for (int i = 0; i < adjList[q.front()].size(); i++) {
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