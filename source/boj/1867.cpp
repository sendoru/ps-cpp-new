// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct BipartiteMatching {
    // n: number of vertices in the left set
    // m: number of vertices in the right set
    int n, m;
    vector<vector<int>> adj;
    vector<int> match, visited;

    BipartiteMatching(int n, int m) : n(n), m(m), adj(n), match(m, -1), visited(n, false) {}

    BipartiteMatching(const vector<vector<int>> &adj) {
        n = adj.size();
        m = 0;
        for (const auto &neighbors : adj) {
            for (int v : neighbors) {
                m = max(m, v + 1);
            }
        }
        this->adj = adj;
        match.assign(m, -1);
        visited.assign(n, false);
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
    }

    bool dfs(int u) {
        if (visited[u]) {
            return false;
        }
        visited[u] = true;

        for (int v : adj[u]) {
            if (match[v] == -1 || dfs(match[v])) {
                match[v] = u;
                return true;
            }
        }
        return false;
    }

    int get_max_matching() {
        int res = 0;
        for (int u = 0; u < n; u++) {
            fill(visited.begin(), visited.end(), false);
            if (dfs(u)) {
                res++;
            }
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<vector<int>> adj(n);
    for (int i = 0; i < k; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        adj[a].push_back(b);
    }

    BipartiteMatching bm(adj);
    cout << bm.get_max_matching();

    return 0;
}