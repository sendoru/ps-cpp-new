// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct Edge {
    int to;
    ll cap, cost;
};

struct MCMF {
    int n;
    vector<vector<ll>> cap, cost;
    vector<ll> dist;
    vector<int> prev;
    ll flow, total_cost;
    int source, sink;

    MCMF(const vector<vector<ll>> &cap, const vector<vector<ll>> &cost, int source, int sink)
        : n(cap.size()), cap(cap), cost(cost), flow(0), total_cost(0), source(source), sink(sink) {
        dist.assign(n, LLONG_MAX);
        prev.assign(n, -1);
    }

    vector<vector<Edge>> get_adj() {
        vector<vector<Edge>> adj(n);
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) {
                if (cap[u][v] > 0) {
                    adj[u].push_back({v, cap[u][v], cost[u][v]});
                }
            }
        }
        return adj;
    }

    void spfa() {
        auto adj = get_adj();
        dist.assign(n, LLONG_MAX);
        prev.assign(n, -1);
        vector<bool> in_queue(n, false);
        queue<int> q;
        dist[source] = 0;
        q.push(source);
        in_queue[source] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            in_queue[u] = false;

            for (const auto &edge : adj[u]) {
                int v = edge.to;
                ll cap_uv = edge.cap;
                ll cost_uv = edge.cost;

                if (cap_uv > 0 && dist[u] + cost_uv < dist[v]) {
                    dist[v] = dist[u] + cost_uv;
                    prev[v] = u;

                    if (!in_queue[v]) {
                        q.push(v);
                        in_queue[v] = true;
                    }
                }
            }
        }
    }

    void calc_mcmf() {
        while (true) {
            spfa();
            if (prev[sink] == -1) {
                break;
            }

            ll path_flow = LLONG_MAX;
            for (int v = sink; v != source; v = prev[v]) {
                int u = prev[v];
                path_flow = min(path_flow, cap[u][v]);
            }

            flow += path_flow;
            for (int v = sink; v != source; v = prev[v]) {
                int u = prev[v];
                cap[u][v] -= path_flow;
                cap[v][u] += path_flow;
                total_cost += path_flow * cost[u][v];
            }
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int sz = n + m + 2;
    vector<vector<ll>> cap(sz, vector<ll>(sz)), cost(sz, vector<ll>(sz));
    for (int i = m + 1; i <= m + n; i++) {
        cin >> cap[i][sz - 1];
    }
    for (int i = 1; i <= m; i++) {
        cin >> cap[0][i];
    }
    for (int i = 1; i <= m; i++) {
        for (int j = m + 1; j <= m + n; j++) {
            cap[i][j] = 1e9;
        }
    }

    for (int i = 1; i <= m; i++) {
        for (int j = m + 1; j <= m + n; j++) {
            cin >> cost[i][j];
            cost[j][i] = -cost[i][j];
        }
    }

    MCMF mcmf(cap, cost, 0, sz - 1);
    mcmf.calc_mcmf();

    cout << mcmf.total_cost << "\n";

    return 0;
}