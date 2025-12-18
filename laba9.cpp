#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int rev;
    long long cap;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<Edge>> g(n + 1);
    
    auto add_edge = [&](int u, int v, long long c) {
        Edge a{v, (int)g[v].size(), c};
        Edge b{u, (int)g[u].size(), 0}; 
        g[u].push_back(a);
        g[v].push_back(b);
    };
    
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        if (w < 0) w = 0;
        add_edge(u, v, w);
    }
    
    int s = 1, t = n;
    long long maxflow = 0;
    
   
    while (true) {
        vector<int> parent_node(n + 1, -1);
        vector<int> parent_edge_idx(n + 1, -1);
        queue<int> q;
        q.push(s);
        parent_node[s] = s;
        
        while (!q.empty() && parent_node[t] == -1) {
            int v = q.front(); q.pop();
            for (int i = 0; i < (int)g[v].size(); ++i) {
                const Edge &e = g[v][i];
                if (e.cap > 0 && parent_node[e.to] == -1) {
                    parent_node[e.to] = v;
                    parent_edge_idx[e.to] = i;
                    q.push(e.to);
                    if (e.to == t) break;
                }
            }
        }
        
        if (parent_node[t] == -1) break; 
        
        long long add = LLONG_MAX;
        int cur = t;
        while (cur != s) {
            int p = parent_node[cur];
            int ei = parent_edge_idx[cur];
            add = min(add, g[p][ei].cap);
            cur = p;
        }
        if (add == 0 || add == LLONG_MAX) break;
        
        cur = t;
        while (cur != s) {
            int p = parent_node[cur];
            int ei = parent_edge_idx[cur];
            Edge &e = g[p][ei];
            e.cap -= add;
            g[cur][e.rev].cap += add;
            cur = p;
        }
        
        maxflow += add;
    }
    
    cout << maxflow << '\n';
    return 0;
}
