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

vector<ll> dijk(vector<vector<pll>> &adj, int s) {
    int n = adj.size();
    vector<ll> dist(n, 1e18);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (dist[u] < d) {
            continue;
        }
        for (auto [v, w] : adj[u]) {
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, b, s, r;
    cin >> n >> b >> s >> r;

    vector<vector<pll>> adj(n), adj_rev(n);
    for (int i = 0; i < r; i++) {
        ll u, v, w;
        cin >> u >> v >> w;
        u--;
        v--;
        adj[u].push_back({v, w});
        adj_rev[v].push_back({u, w});
    }

    vector<ll> dist = dijk(adj, b), dist_rev = dijk(adj_rev, b);
    vector<int> order(b);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) {
        return dist[a] + dist_rev[a] < dist[b] + dist_rev[b];
    });

    vector<ll> pf_sum(b + 1);
    for (int i = 0; i < b; i++) {
        pf_sum[i + 1] = pf_sum[i] + dist[order[i]] + dist_rev[order[i]];
    }

    vector<vector<ll>> dp(s + 1, vector<ll>(b + 1, 1e18));

    function<void(int, int, int, int, int)> solve =
        [&](int g, int l, int r, int lo, int hi) {
            if (l > r) {
                return;
            }

            int m = (l + r) / 2;
            int opt = -1;
            for (int i = lo; i <= min(hi, m); i++) {
                ll cost = dp[g - 1][i] + (pf_sum[m] - pf_sum[i]) * (m - i - 1);
                if (cost < dp[g][m]) {
                    dp[g][m] = cost;
                    opt = i;
                }
            }

            solve(g, l, m - 1, lo, opt);
            solve(g, m + 1, r, opt, hi);
        };

    for (int i = 0; i <= b; i++) {
        dp[1][i] = pf_sum[i] * (i - 1);
    }

    for (int g = 2; g <= s; g++) {
        solve(g, 0, b, 0, b);
    }

    cout << dp.back().back();

    return 0;
}