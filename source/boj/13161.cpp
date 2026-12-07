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

    int n;
    cin >> n;

    vector<int> color(n), id(n);
    int zero_cnt = 0;

    for (int i = 0; i < n; i++) {
        cin >> color[i];
        if (color[i] == 0) {
            id[i] = zero_cnt + 1;
            zero_cnt++;
        }
    }

    int source = 0;
    int sink = zero_cnt + 1;

    Flow flow(zero_cnt + 2, source, sink);

    ll base = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int c;
            cin >> c;

            if (i >= j || c == 0)
                continue;

            int a = color[i], b = color[j];

            if (a == 0 && b == 0) {
                flow.add_edge(id[i], id[j], c);
                flow.add_edge(id[j], id[i], c);
            } else if (a == 0) {
                if (b == 1)
                    flow.add_edge(source, id[i], c);
                else
                    flow.add_edge(id[i], sink, c);
            } else if (b == 0) {
                if (a == 1)
                    flow.add_edge(source, id[j], c);
                else
                    flow.add_edge(id[j], sink, c);
            } else if (a != b) {
                base += c;
            }
        }
    }

    cout << base + flow.max_flow() << "\n";

    vector<int> c1, c2;

    for (int i = 0; i < n; i++) {
        if (color[i] == 1 ||
            (color[i] == 0 && flow.level[id[i]] != -1)) {
            c1.push_back(i + 1);
        } else {
            c2.push_back(i + 1);
        }
    }

    for (int x : c1) {
        cout << x << " ";
    }
    cout << "\n";
    for (int x : c2) {
        cout << x << " ";
    }
    cout << "\n"; // 아니 좀
}
