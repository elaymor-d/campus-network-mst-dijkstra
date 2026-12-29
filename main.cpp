#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Algorithms.h"

struct PrintableEdge {
    std::string a;
    std::string b;
    long long weight;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    int m = 0;
    if (!(std::cin >> n >> m)) {
        return 0;
    }

    Graph graph;
    graph.names.resize(n);
    std::unordered_map<std::string, int> nameToId;
    nameToId.reserve(static_cast<size_t>(n) * 2);

    for (int i = 0; i < n; ++i) {
        std::cin >> graph.names[i];
        nameToId[graph.names[i]] = i;
    }

    graph.edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        std::string uName, vName;
        long long w = 0;
        std::cin >> uName >> vName >> w;
        graph.edges.push_back({nameToId[uName], nameToId[vName], w});
    }

    std::string sourceName, targetName;
    std::cin >> sourceName >> targetName;
    int sourceId = nameToId[sourceName];
    int targetId = nameToId[targetName];

    MSTResult mst = minimumSpanningTree(graph);
    PathResult path = shortestPath(graph, sourceId, targetId);

    // Output MST
    std::cout << "MST\n";
    if (!mst.exists) {
        std::cout << "NONE\n";
    } else {
        std::cout << mst.totalWeight << " " << mst.selectedEdges.size() << "\n";

        std::vector<PrintableEdge> outEdges;
        outEdges.reserve(mst.selectedEdges.size());
        for (const Edge& e : mst.selectedEdges) {
            std::string first = graph.names[e.u];
            std::string second = graph.names[e.v];
            if (second < first) {
                std::swap(first, second);
            }
            outEdges.push_back({first, second, e.weight});
        }

        std::sort(outEdges.begin(), outEdges.end(),
                  [](const PrintableEdge& x, const PrintableEdge& y) {
                      if (x.weight != y.weight) return x.weight < y.weight;
                      if (x.a != y.a) return x.a < y.a;
                      return x.b < y.b;
                  });

        for (const PrintableEdge& e : outEdges) {
            std::cout << e.a << " " << e.b << " " << e.weight << "\n";
        }
    }

    // Output DIJKSTRA
    std::cout << "DIJKSTRA\n";
    if (!path.exists) {
        std::cout << "NO_PATH\n";
    } else {
        std::cout << path.totalWeight << " " << (path.vertices.size() - 1) << "\n";
        for (size_t i = 0; i < path.vertices.size(); ++i) {
            if (i > 0) std::cout << " ";
            std::cout << graph.names[path.vertices[i]];
        }
        std::cout << "\n";
    }

    return 0;
}