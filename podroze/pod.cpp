#include <iostream>
#include <vector>
#include <cmath>

#define IO_SYNC()                                                   \
    do{                                                             \
        std::ios::sync_with_stdio(false);                           \
        std::cin.tie(nullptr);                                      \
    } while(0)

#define int int32_t

int n, l;
std::vector<std::vector<int>> adj;

int timer;
std::vector<int> tin, tout, depth;
std::vector<std::vector<int>> up;

void dfs(int v, int p, int d)
{
    depth[v] = d;
    tin[v] = ++timer;
    up[v][0] = p;
    for (int i = 1; i <= l; ++i)
        up[v][i] = up[up[v][i-1]][i-1];

    for (int u : adj[v]) {
        if (u != p)
            dfs(u, v, d + 1);
    }

    tout[v] = ++timer;
}

bool is_ancestor(int u, int v)
{
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int lca(int u, int v)
{
    if (is_ancestor(u, v))
        return u;
    if (is_ancestor(v, u))
        return v;
    for (int i = l; i >= 0; --i) {
        if (!is_ancestor(up[u][i], v))
            u = up[u][i];
    }
    return up[u][0];
}

void preprocess(int root) {
    tin.resize(n);
    tout.resize(n);
    depth.resize(n);
    timer = 0;
    l = ceil(log2(n));
    up.assign(n, std::vector<int>(l + 1));
    dfs(root, root, 0);
}

int main(void)
{
    IO_SYNC();
    
    int q;
    std::cin >> n >> q;

    adj.resize(n);

    auto add_edge = [](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    for (int i = 0; i < n-1; ++i)
    {
        int v,u;
        std::cin >> v >> u;
        add_edge(v-1,u-1);
    }

    // Make 0 root
    preprocess(0);

    for (int i = 0; i < q; ++i)
    {
        int a,b,c;
        std::cin >> a >> b >> c;
        --a, --b, --c;

        int d_a = depth[a];
        int d_b = depth[b];
        int d_c = depth[c];

        int droga = (d_a + d_b - 2*depth[lca(a,b)]) + (d_a + d_c - 2*depth[lca(a,c)]) + (d_b + d_c - 2*depth[lca(b,c)]);
        droga /= 2;
        
        std::cout << droga << "\n";
    }

    return 0;
}