#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"

#include <algorithm>
#include <numeric>
#include <set>
#include <utility>
#include <vector>

namespace {

struct DSU {
    std::vector<int> parent;
    explicit DSU(int n) : parent(n) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        parent[b] = a;
        return true;
    }
};

bool isValidMST(const Graph& graph, const MSTResult& res) {
    int n = static_cast<int>(graph.names.size());
    if (!res.exists) return false;
    if (n == 1) {
        return res.selectedEdges.empty() && res.totalWeight == 0;
    }
    if (static_cast<int>(res.selectedEdges.size()) != n - 1) return false;

    std::set<std::pair<int, int>> inputEdges;
    for (const Edge& e : graph.edges) {
        inputEdges.insert({std::min(e.u, e.v), std::max(e.u, e.v)});
    }

    std::set<std::pair<int, int>> seen;
    DSU dsu(n);
    long long sum = 0;

    for (const Edge& e : res.selectedEdges) {
        if (e.u < 0 || e.u >= n || e.v < 0 || e.v >= n) return false;
        int a = std::min(e.u, e.v);
        int b = std::max(e.u, e.v);

        if (!inputEdges.count({a, b})) return false;
        if (!seen.insert({a, b}).second) return false;
        if (!dsu.unite(a, b)) return false;

        sum += e.weight;
    }

    int root = dsu.find(0);
    for (int i = 1; i < n; ++i) {
        if (dsu.find(i) != root) return false;
    }

    return sum == res.totalWeight;
}

} // namespace

TEST_CASE("MST - Sample graph (4 buildings, 6 edges): catches wrong greedy choice or weight sum") {
    Graph g;
    g.names = {"A", "B", "C", "D"};
    g.edges = {
        {0, 1, 2}, {1, 2, 2}, {0, 2, 3},
        {2, 3, 1}, {0, 3, 9}, {1, 3, 7}
    };

    MSTResult res = minimumSpanningTree(g);
    CHECK(res.exists);
    CHECK(isValidMST(g, res));
    CHECK(res.totalWeight == 5);
}

TEST_CASE("MST - Single vertex (n=1, m=0): catches off-by-one or empty queue crash") {
    Graph g;
    g.names = {"A"};
    g.edges = {};

    MSTResult res = minimumSpanningTree(g);
    CHECK(res.exists);
    CHECK(isValidMST(g, res));
    CHECK(res.selectedEdges.empty());
    CHECK(res.totalWeight == 0);
}

TEST_CASE("MST - Disconnected graph: catches returning a partial spanning tree instead of exists=false") {
    Graph g;
    g.names = {"A", "B", "C", "D"};
    g.edges = {
        {0, 1, 3},
        {2, 3, 4}
    };

    MSTResult res = minimumSpanningTree(g);
    CHECK_FALSE(res.exists);
    CHECK(res.selectedEdges.empty());
    CHECK(res.totalWeight == 0);
}

TEST_CASE("MST - Multiple optimal MSTs (equal weights): checks validity and optimal weight") {
    Graph g;
    g.names = {"A", "B", "C", "D"};
    g.edges = {
        {0, 1, 1},
        {1, 2, 1},
        {2, 3, 1},
        {3, 0, 1}
    };

    MSTResult res = minimumSpanningTree(g);
    CHECK(res.exists);
    CHECK(isValidMST(g, res));
    CHECK(res.totalWeight == 3);
}
