// #include "atcoder/all"
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct Flow {
    struct Edge {
        int to;
        ll cap;
        ll flow;
        Edge *rev;
        Edge(int to, ll cap, ll flow) : to(to), cap(cap), flow(flow) {}
        void add_flow(int f) {
            flow += f;
            rev->flow -= f;
        }
    };

    vector<vector<Edge *>> adj;
    vector<int> level;
    vector<int> idx;

    int n, source, sink;
    Flow(int n, int source, int sink) : n(n), source(source), sink(sink) {
        adj.resize(n);
        level.resize(n);
        idx.resize(n);
    }

    void add_edge(int u, int v, ll cap) {
        Edge *uv = new Edge(v, cap, 0);
        Edge *vu = new Edge(u, 0, 0);
        uv->rev = vu;
        vu->rev = uv;
        adj[u].push_back(uv);
        adj[v].push_back(vu);
    }

    bool bfs() {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        q.push(source);
        level[source] = 0;
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            for (Edge *e : adj[cur]) {
                if (level[e->to] == -1 && e->flow < e->cap) {
                    level[e->to] = level[cur] + 1;
                    q.push(e->to);
                }
            }
        }
        return level[sink] != -1;
    }

    ll dfs(int cur, ll flow) {
        if (cur == sink) {
            return flow;
        }

        for (int &i = idx[cur]; i < adj[cur].size(); i++) {
            Edge *e = adj[cur][i];
            if (level[e->to] == level[cur] + 1 && e->flow < e->cap) {
                int f = dfs(e->to, min(flow, e->cap - e->flow));
                if (f > 0) {
                    e->add_flow(f);
                    return f;
                }
            }
        }
        return 0;
    }

    ll max_flow() {
        ll flow = 0;
        while (bfs()) {
            fill(idx.begin(), idx.end(), 0);
            while (true) {
                int f = dfs(source, 1e18);
                if (f == 0) {
                    break;
                }
                flow += f;
            }
        }
        return flow;
    }

    ~Flow() {
        for (int i = 0; i < n; i++) {
            for (Edge *e : adj[i]) {
                delete e;
            }
        }
    }
};

void solve() {
    int n, m;
    cin >> n >> m;
    int s = 0, t = n - 1;
    vector<array<int, 3>> edges(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        int c;
        cin >> u >> v >> c;
        u--, v--;
        edges[i] = {u, v, c};
    }

    Flow flow(n, s, t);
    for (auto [u, v, c] : edges) {
        flow.add_edge(u, v, c);
    }

    ll max_flow = flow.max_flow();
    int ans = 0;

    vector<vector<bool>> reachable(n, vector<bool>(n));
    for (int i = 0; i < n; i++) {
        for (Flow::Edge *e : flow.adj[i]) {
            if (e->flow < e->cap) {
                reachable[i][e->to] = true;
            }
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (reachable[i][k] && reachable[k][j]) {
                    reachable[i][j] = true;
                }
            }
        }
    }

    for (auto [u, v, c] : edges) {
        if (!reachable[u][v]) {
            ans++;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}