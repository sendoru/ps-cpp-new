// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

const ll INF = (ll)1e18;

struct Flow {
    int n, source, sink;

    vector<vector<ll>> cap;
    vector<int> level, idx;

    Flow(int n, int source, int sink)
        : n(n), source(source), sink(sink),
          cap(n, vector<ll>(n)),
          level(n), idx(n) {}

    Flow(int n, int source, int sink, const vector<vector<ll>> &cap)
        : n(n), source(source), sink(sink),
          cap(cap),
          level(n), idx(n) {}

    void add_edge(int u, int v, ll c) {
        cap[u][v] += c;
    }

    bool bfs() {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        q.push(source);
        level[source] = 0;

        while (!q.empty()) {
            int cur = q.front();
            q.pop();

            for (int nxt = 0; nxt < n; nxt++) {
                if (level[nxt] == -1 && cap[cur][nxt] > 0) {
                    level[nxt] = level[cur] + 1;
                    if (nxt == sink) {
                        return true;
                    }
                    q.push(nxt);
                }
            }
        }

        return false;
    }

    ll dfs(int cur, ll flow) {
        if (cur == sink) {
            return flow;
        }

        ll pushed = 0;
        for (int &nxt = idx[cur]; nxt < n; nxt++) {
            if (level[nxt] != level[cur] + 1 || cap[cur][nxt] <= 0) {
                continue;
            }

            ll f = dfs(nxt, min(flow - pushed, cap[cur][nxt]));
            if (f == 0) {
                continue;
            }

            cap[cur][nxt] -= f;
            cap[nxt][cur] += f;
            pushed += f;
            if (pushed == flow) {
                break;
            }
        }

        return pushed;
    }

    ll max_flow() {
        ll res = 0;
        while (bfs()) {
            fill(idx.begin(), idx.end(), 0);
            res += dfs(source, INF);
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<ll>> cap(2 * n, vector<ll>(2 * n));

    ll s, t;
    cin >> s >> t;
    s--;
    t--;

    for (int i = 0; i < n; i++) {
        ll c;
        cin >> c;
        cap[2 * i][2 * i + 1] = c;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        cap[2 * (u - 1) + 1][2 * (v - 1)] = INF;
        cap[2 * (v - 1) + 1][2 * (u - 1)] = INF;
    }

    Flow flow(2 * n, 2 * s, 2 * t + 1, cap);

    ll max_flow = flow.max_flow();
    vector<ll> blocked;
    for (int i = 0; i < n; i++) {
        if (flow.level[2 * i] != -1 && flow.level[2 * i + 1] == -1) {
            blocked.push_back(i + 1);
        }
    }

    for (auto node : blocked) {
        cout << node << " ";
    }

    return 0;
}