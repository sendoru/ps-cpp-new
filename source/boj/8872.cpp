// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

vector<ll> dist;
vector<int> parents;

pll get_diam_and_rad(vector<vector<pll>> &adj, int start) {
    // 1. bfs from start -> f1
    queue<int> q;
    vector<int> visited_list;
    q.push(start);
    dist[start] = 0;
    int f1 = start;
    visited_list.push_back(start);
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (auto &[nxt, w] : adj[cur]) {
            if (dist[nxt] == -1) {
                dist[nxt] = dist[cur] + w;
                visited_list.push_back(nxt);
                q.push(nxt);
                if (dist[nxt] > dist[f1]) {
                    f1 = nxt;
                }
            }
        }
    }
    for (int v : visited_list) {
        dist[v] = -1;
    }

    // 2. bfs from f1 -> f2
    q.push(f1);
    dist[f1] = 0;
    int f2 = f1;
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (auto &[nxt, w] : adj[cur]) {
            if (dist[nxt] == -1) {
                dist[nxt] = dist[cur] + w;
                q.push(nxt);
                parents[nxt] = cur;
                if (dist[nxt] > dist[f2]) {
                    f2 = nxt;
                }
            }
        }
    }

    ll diameter = dist[f2];
    ll radius = 1e18;
    int cur = f2;
    while (cur != f1) {
        radius = min(radius, max(dist[cur], diameter - dist[cur]));
        cur = parents[cur];
    }
    radius = min(radius, max(dist[f1], diameter - dist[f1]));

    // do not reset visited and others
    // to prevent re-visiting the same component
    return {diameter, radius};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, m, l;
    cin >> n >> m >> l;
    vector<vector<pll>> adj(n);
    dist.resize(n, -1);
    parents.resize(n, -1);
    for (int i = 0; i < m; i++) {
        ll u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<pll> diam_and_rads;
    for (int i = 0; i < n; i++) {
        if (dist[i] == -1) {
            diam_and_rads.push_back(get_diam_and_rad(adj, i));
        }
    }

    priority_queue<pll> pq;
    ll ans = 0;
    for (auto &[diam, rad] : diam_and_rads) {
        pq.push({rad, diam});
        ans = max(ans, diam);
    }
    while (!pq.empty()) {
        auto [r1, d1] = pq.top();
        pq.pop();
        if (pq.empty()) {
            ans = max(ans, d1);
            break;
        }
        auto [r2, d2] = pq.top();
        pq.pop();

        ll new_diam = max({d1, d2, r1 + r2 + l});
        ans = max(ans, new_diam);
        ll new_rad = max(r1, r2 + l);
        pq.push({new_rad, new_diam});
    }

    cout << ans;

    return 0;
}