#include "WeightedGraph.h"
#include <iostream>
#include <iomanip>
#include <queue>                    // std::queue and std::priority_queue
#include <functional>               // std::greater: makes a MIN-heap
#include <algorithm>                // std::reverse
using namespace std;

WeightedGraph::WeightedGraph(int vertices, bool isDirected)
{
    numVertices = vertices;
    numEdges = 0;
    directed = isDirected;
    adjList.resize(vertices);       // one empty list per vertex
}

// ============================ Q1 ============================
PathResult WeightedGraph::bfs(int source) const
{
    PathResult result = emptyResult();
    if (source < 0 || source >= numVertices)
        return result;

    std::queue<int> q;
    result.dist[source] = 0;
    q.push(source);
    result.pushes = 1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result.order.push_back(u);

        for (const Edge& e : adjList[u]) {
            int v = e.to;
            if (result.dist[v] == INF) {
                result.dist[v] = result.dist[u] + 1;
                result.parent[v] = u;
                q.push(v);
                result.pushes++;
            }
        }
    }
    return result;
}

// ============================ Q2 ============================
vector<int> WeightedGraph::pathTo(const PathResult& result,
                                  int destination) const
{
    vector<int> path;
    if (destination < 0 || destination >= numVertices)
        return path;
    if (result.dist[destination] == INF)
        return path;

    int v = destination;
    while (v != -1) {
        path.push_back(v);
        v = result.parent[v];
    }
    std::reverse(path.begin(), path.end());
    return path;
}

// ============================ Q3 ============================
int WeightedGraph::countComponents() const
{
    int components = 0;
    std::vector<bool> visited(numVertices, false);

    for (int v = 0; v < numVertices; v++) {
        if (!visited[v]) {
            components++;
            PathResult result = bfs(v);
            for (int i = 0; i < numVertices; i++) {
                if (result.dist[i] != INF)
                    visited[i] = true;
            }
        }
    }
    return components;
}

// ============================ Q4 ============================
int WeightedGraph::pathCost(const vector<int>& path) const
{
    if (path.size() < 2)
        return 0;

    int cost = 0;
    for (size_t i = 0; i + 1 < path.size(); i++) {
        int u = path[i];
        int v = path[i + 1];
        int w = 0;
        if (!getWeight(u, v, w))
            return INF;
        cost += w;
    }
    return cost;
}

// ============================ Q5 ============================
// (distance, vertex): pairs are compared by the distance first
typedef pair<int, int> Entry;

PathResult WeightedGraph::dijkstra(int source, int stopAt) const
{
    PathResult result = emptyResult();
    if (source < 0 || source >= numVertices)
        return result;

    // MIN-heap: greater<> puts the SMALLEST entry on top
    priority_queue<Entry, vector<Entry>, greater<Entry>> heap;
    std::vector<bool> finished(numVertices, false);

    result.dist[source] = 0;
    heap.push(Entry(0, source));
    result.pushes = 1;

    while (!heap.empty()) {
        Entry e = heap.top();
        heap.pop();
        int u = e.second;
        int du = e.first;

        if (finished[u])
            continue;

        finished[u] = true;
        result.order.push_back(u);

        if (u == stopAt)
            break;

        for (const Edge& edge : adjList[u]) {
            int v = edge.to;
            int w = edge.weight;
            if (finished[v])
                continue;
            int newDist = du + w;
            if (newDist < result.dist[v]) {
                result.dist[v] = newDist;
                result.parent[v] = u;
                heap.push(Entry(newDist, v));
                result.pushes++;
            }
        }
    }
    return result;
}

// ============================ Q7 ============================
bool WeightedGraph::hasNegativeWeight() const
{
    for (int u = 0; u < numVertices; u++) {
        for (const Edge& e : adjList[u]) {
            if (e.weight < 0)
                return true;
        }
    }
    return false;
}

// ============================ given ============================
bool WeightedGraph::addEdge(int source, int destination, int weight)
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;               // no such vertex
    if (source == destination)
        return false;               // no loops
    int old = 0;
    if (getWeight(source, destination, old))
        return false;               // the edge is already there
    adjList[source].push_back({ destination, weight });
    if (!directed)
        adjList[destination].push_back({ source, weight }); // and back
    numEdges++;
    return true;
}

bool WeightedGraph::getWeight(int source, int destination,
                              int& weight) const
{
    if (source < 0 || source >= numVertices)
        return false;
    for (const Edge& e : adjList[source]) {
        if (e.to == destination) {
            weight = e.weight;
            return true;
        }
    }
    return false;                   // no edge source -> destination
}

int WeightedGraph::vertexCount() const
{
    return numVertices;
}

int WeightedGraph::edgeCount() const
{
    return numEdges;
}

void WeightedGraph::display() const
{
    for (int u = 0; u < numVertices; u++) {
        cout << setw(4) << u << ":";
        for (const Edge& e : adjList[u])
            cout << " " << e.to << "(" << e.weight << ")";
        cout << endl;
    }
}

PathResult WeightedGraph::emptyResult() const
{
    PathResult result;
    result.dist.assign(numVertices, INF);       // nothing is reached yet
    result.parent.assign(numVertices, -1);      // nobody has a parent
    result.pushes = 0;
    return result;
}