// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n), adj_rev(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        adj[u].push_back(v);
        adj_rev[v].push_back(u);
    }

    vector<vector<int>> sccs;
    vector<int> scc_id(n, -1);
    vector<int> post_order;
    vector<bool> visited(n, false);

    function<void(int)> dfs = [&](int u) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) {
                dfs(v);
            }
        }
        post_order.push_back(u);
    };

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i);
        }
    }

    reverse(post_order.begin(), post_order.end());

    visited.assign(n, false);
    function<void(int, int)> dfs_rev = [&](int u, int id) {
        visited[u] = true;
        scc_id[u] = id;
        sccs[id].push_back(u);
        for (int v : adj_rev[u]) {
            if (!visited[v]) {
                dfs_rev(v, id);
            }
        }
    };

    int scc_cnt = 0;
    for (int u : post_order) {
        if (!visited[u]) {
            sccs.push_back(vector<int>());
            dfs_rev(u, scc_cnt);
            scc_cnt++;
        }
    }

    vector<vector<int>> scc_adj(scc_cnt);
    vector<int> scc_indeg(scc_cnt, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            if (scc_id[u] != scc_id[v]) {
                scc_adj[scc_id[u]].push_back(scc_id[v]);
            }
        }
    }

    for (int i = 0; i < scc_cnt; i++) {
        sort(scc_adj[i].begin(), scc_adj[i].end());
        scc_adj[i].erase(unique(scc_adj[i].begin(), scc_adj[i].end()), scc_adj[i].end());
    }

    for (int i = 0; i < scc_cnt; i++) {
        for (int v : scc_adj[i]) {
            scc_indeg[v]++;
        }
    }

    // maximal distance dp
    vector<int> dp(scc_cnt, 0);
    queue<int> q;
    for (int i = 0; i < scc_cnt; i++) {
        if (scc_indeg[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : scc_adj[u]) {
            dp[v] = max(dp[v], dp[u] + 1);
            scc_indeg[v]--;
            if (scc_indeg[v] == 0) {
                q.push(v);
            }
        }
    }

    int max_dist = *max_element(dp.begin(), dp.end());
    if (max_dist != scc_cnt - 1) {
        cout << 0;
        return 0;
    }

    int start_scc = find(dp.begin(), dp.end(), 0) - dp.begin();
    cout << sccs[start_scc].size() << '\n';
    sort(sccs[start_scc].begin(), sccs[start_scc].end());
    for (int u : sccs[start_scc]) {
        cout << u + 1 << ' ';
    }

    return 0;
}