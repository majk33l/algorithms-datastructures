#include <iostream>
#include <cstdint>
#include <vector>
#include <stdint.h>
#include <cmath>
#include <set>
#include <utility>

#define IO_SYNC()                                                   \
    do{                                                             \
        std::ios::sync_with_stdio(false);                           \
        std::cin.tie(nullptr);                                      \
    } while(0)

struct PriorityQueue {
    std::set<std::pair<int64_t,int>> s;
    std::vector<std::set<std::pair<int64_t,int>>::iterator> where;
    const int64_t INF = (int64_t)1e18;

    PriorityQueue(int n) : where(n, s.end()) {}

    bool empty() const {
        return s.empty();
    }

    void push(int node, int64_t priority) {
        auto it = s.insert({priority, node}).first;
        where[node] = it;
    }

    void decreaseKey(int node, int64_t newPriority) {
        auto it = where[node];
        if (it == s.end()) return;
        if (newPriority >= it->first) return;

        s.erase(it);
        auto newIt = s.insert({newPriority, node}).first;
        where[node] = newIt;
    }

    std::pair<int64_t,int> extractMin() {
        auto it = s.begin();
        auto res = *it;
        where[it->second] = s.end();
        s.erase(it);
        return res;
    }
};

struct g_node
{
    std::vector<int32_t> adj;   // Adjacent g_nodes
    std::vector<int32_t> w;     // Weights of adjacent paths
    int32_t prev = -1;          // Previos g_node on shortest path
    int64_t dist = INT64_MAX;   // Distance from source to g_node
};

int main(void)
{
    IO_SYNC();

    // Read data
    int32_t n,m;
    std::cin >> n >> m;

    std::vector<struct g_node> graph(n);
    std::vector<struct g_node> reversed_graph(n);

    for (int32_t i=0; i<m; ++i)
    {
        int32_t a,b,c;
        std::cin >> a >> b >> c;

        graph[a].adj.push_back(b);
        graph[a].w.push_back(c);

        reversed_graph[b].adj.push_back(a);
        reversed_graph[b].w.push_back(c);
    }

    // Init values fo djikstra

    struct PriorityQueue q = PriorityQueue(n);

    graph[0].dist = 0;
    q.push(0, 0);

    for (int32_t i=1; i<n; ++i)
       q.push(i, INT64_MAX);

    // Start first dijkstra
    while (!q.empty())
    {
        std::pair<int64_t,int> t = q.extractMin();
        int32_t u = t.second;

        for (int32_t i=0; i<graph[u].adj.size(); ++i)
        {
            int32_t v = graph[u].adj[i];

            if (graph[u].dist != INT64_MAX)
            {
                int64_t alt_dist = graph[u].dist + graph[u].w[i];
                if (alt_dist < graph[v].dist)
                {
                    graph[v].prev = u;
                    graph[v].dist = alt_dist;

                    q.decreaseKey(v, alt_dist);
                }
            }
        }
    }

    reversed_graph[n-1].dist = 0;
    q.push(n-1, 0);

    for (int32_t i=0; i<n-1 ; ++i)
       q.push(i, INT64_MAX);

    // Start second dijkstra
    while (!q.empty())
    {
        std::pair<int64_t,int> t = q.extractMin();
        int32_t u = t.second;

        for (int32_t i=0; i<reversed_graph[u].adj.size(); ++i)
        {
            int32_t v = reversed_graph[u].adj[i];
            if (reversed_graph[u].dist != INT64_MAX)
            {
                int64_t alt_dist = reversed_graph[u].dist + reversed_graph[u].w[i];

                if (alt_dist < reversed_graph[v].dist)
                {
                    reversed_graph[v].prev = u;
                    reversed_graph[v].dist = alt_dist;

                    q.decreaseKey(v, alt_dist);
                }
            }
        }
    }

    int64_t d = INT64_MAX;
    for (int i=0; i < n; ++i)
        d = std::min(d, std::max(graph[i].dist, reversed_graph[i].dist));

    std::cout << d;

    return 0;
}
