#include "Algorithms.h"

#include <functional>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

// Shared internal undirected graph representation (adjacency list).
// adj[u] holds pairs of {neighbor, weight}.
std::vector<std::vector<std::pair<int, long long>>> buildAdjacencyList(const Graph& graph) {
    int n = static_cast<int>(graph.names.size());
    std::vector<std::vector<std::pair<int, long long>>> adj(n);

    for (const Edge& e : graph.edges) {
        adj[e.u].push_back({e.v, e.weight});
        adj[e.v].push_back({e.u, e.weight});
    }
    return adj;
}

// ---------- Person A (Ilay): Prim's Minimum Spanning Tree ----------
MSTResult minimumSpanningTree(const Graph& graph) {
    int n = static_cast<int>(graph.names.size());
    if (n == 0) {
        return {false, 0, {}};
    }
    if (n == 1) {
        return {true, 0, {}};
    }

    auto adj = buildAdjacencyList(graph);

    // Min-heap storing {weight, from, to}
    using PQEntry = std::tuple<long long, int, int>;
    std::priority_queue<PQEntry, std::vector<PQEntry>, std::greater<PQEntry>> pq;

    std::vector<bool> visited(n, false);
    std::vector<Edge> selectedEdges;
    long long totalWeight = 0;
    int visitedCount = 0;

    // Start Prim at vertex 0
    visited[0] = true;
    visitedCount = 1;
    for (const auto& [neighbor, weight] : adj[0]) {
        pq.push({weight, 0, neighbor});
    }

    while (!pq.empty() && visitedCount < n) {
        auto [weight, from, to] = pq.top();
        pq.pop();

        if (visited[to]) {
            continue;
        }

        visited[to] = true;
        ++visitedCount;
        totalWeight += weight;
        selectedEdges.push_back({from, to, weight});

        for (const auto& [next, nextWeight] : adj[to]) {
            if (!visited[next]) {
                pq.push({nextWeight, to, next});
            }
        }
    }

    if (visitedCount < n) {
        return {false, 0, {}};
    }
    return {true, totalWeight, selectedEdges};
}

// ---------- Person B (Roi): Dijkstra's Shortest Path ----------
PathResult shortestPath(const Graph& graph, int source, int target) {
    (void)graph;
    (void)source;
    (void)target;
    return {false, 0, {}};
}