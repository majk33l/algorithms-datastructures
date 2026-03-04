#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

#define IO_SYNC()                                                   \
    do{                                                             \
        std::ios::sync_with_stdio(false);                           \
        std::cin.tie(nullptr);                                      \
    } while(0)

int main() {
    IO_SYNC();

    int32_t n, m, k;
    std::cin >> n >> m >> k;

    if (k == 0)
    {
        std::cout << 0 << std::endl;
        return 0;
    }

    std::vector<int32_t> p(n + 1);
    for (int32_t i = 1; i <= n; i++)
    {
        std::cin >> p[i];
    }

    std::vector<std::vector<int>> reverse_graph(n + 1);
    std::vector<int32_t> in_degree(n + 1, 0);
    std::vector<std::vector<int32_t>> graph(n + 1);

    for (int32_t i = 0; i < m; i++)
    {
        int32_t a, b;
        std::cin >> a >> b;
        reverse_graph[a].push_back(b);
        graph[b].push_back(a);
        in_degree[a]++;
    }

    std::vector<int32_t> order;
    std::queue<int32_t> q;

    for (int32_t i = 1; i <= n; i++)
        if (in_degree[i] == 0) q.push(i);

    while (!q.empty())
    {
        int32_t v = q.front();
        q.pop();
        order.push_back(v);

        for (int32_t u : graph[v])
        {
            in_degree[u]--;
            if (in_degree[u] == 0)
                q.push(u);
        }
    }

    std::vector<int32_t> min_to_complete(n + 1);

    for (int32_t v : order)
    {
        min_to_complete[v] = p[v];

        for (int32_t dep : reverse_graph[v])
            min_to_complete[v] = std::max(min_to_complete[v], min_to_complete[dep]);
    }

    std::vector<int32_t> results;
    for (int32_t i = 1; i <= n; i++)
        results.push_back(min_to_complete[i]);

    std::nth_element(results.begin(), results.begin() + k - 1, results.end());

    std::cout << results[k - 1] << std::endl;

    return 0;
}