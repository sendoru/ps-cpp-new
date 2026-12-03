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

    ll n, m;
    cin >> n >> m;
    vector<vector<array<ll, 3>>> adj(n);

    vector<ll> dist_goals(n, 0);
    for (int i = 1; i < n; i++) {
        cin >> dist_goals[i];
    }

    for (int i = 0; i < m; i++) {
        ll s, e, min_l, max_l;
        cin >> s >> e >> min_l >> max_l;
        s--;
        e--;
        adj[s].push_back({e, min_l, max_l});
        adj[e].push_back({s, min_l, max_l});
    }

    vector<array<ll, 2>> dist_nodes;
    for (int i = 1; i < n; i++) {
        dist_nodes.push_back({dist_goals[i], i});
    }

    sort(dist_nodes.begin(), dist_nodes.end());

    ll ans = 1;
    vector<bool> visited(n, false);
    visited[0] = true;
    for (auto &[dist_goal, node] : dist_nodes) {
        ll cnt_geq = 1, cnt_greater = 1;
        bool reachable = false;
        for (auto [prev_node, min_l, max_l] : adj[node]) {
            if (!visited[prev_node]) {
                continue;
            }
            reachable = true;
            ll min_l_2 = dist_goal - dist_goals[prev_node];
            ll geq_lb = max(min_l, min_l_2);
            ll greater_lb = max(min_l, min_l_2 + 1);
            cnt_geq = (cnt_geq * max(0ll, max_l - geq_lb + 1)) % MOD1;
            cnt_greater = (cnt_greater * max(0ll, max_l - greater_lb + 1)) % MOD1;
        }
        ans = (ans * (cnt_geq - cnt_greater + MOD1) % MOD1) % MOD1;
        if (!reachable) {
            cout << 0;
            return 0;
        }
        visited[node] = true;
    }

    cout << ans;

    return 0;
}