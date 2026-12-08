// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct Dsu {
    int n;
    vector<int> roots;
    vector<int> sizes;

    Dsu(int n) : n(n), roots(n), sizes(n, 1) {
        iota(roots.begin(), roots.end(), 0);
    }

    int find(int x) {
        if (roots[x] == x) {
            return x;
        }
        return roots[x] = find(roots[x]);
    }

    int get_size(int x) {
        return sizes[find(x)];
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) {
            return;
        }
        if (sizes[x] < sizes[y]) {
            swap(x, y);
        }
        roots[y] = x;
        sizes[x] += sizes[y];
    }
};

struct Tree {
    int n;
    vector<int> depths;
    vector<vector<int>> parents;
    vector<vector<int>> max_costs;

    Tree(vector<vector<pii>> &adj) {
        n = adj.size();
        int max_log = 1;
        while ((1 << max_log) <= n) {
            max_log++;
        }
        depths.assign(n, 0);
        parents.assign(max_log, vector<int>(n, -1));
        max_costs.assign(max_log, vector<int>(n, -1e9));

        function<void(int)> dfs = [&](int v) {
            for (auto &[u, cost] : adj[v]) {
                if (u == parents[0][v]) {
                    continue;
                }
                depths[u] = depths[v] + 1;
                parents[0][u] = v;
                max_costs[0][u] = cost;
                dfs(u);
            }
        };

        dfs(0);

        for (int k = 1; k < max_log; k++) {
            for (int v = 0; v < n; v++) {
                if (parents[k - 1][v] != -1) {
                    parents[k][v] = parents[k - 1][parents[k - 1][v]];
                    max_costs[k][v] = max(max_costs[k - 1][v], max_costs[k - 1][parents[k - 1][v]]);
                }
            }
        }
    }

    int query(int u, int v) {
        if (u == v) {
            return -1e9;
        }
        int res = -1e9;
        if (depths[u] < depths[v]) {
            swap(u, v);
        }
        int diff = depths[u] - depths[v];
        for (int k = 0; k < parents.size(); k++) {
            if ((diff >> k) & 1) {
                res = max(res, max_costs[k][u]);
                u = parents[k][u];
            }
        }
        if (u == v) {
            return res;
        }
        for (int k = parents.size() - 1; k >= 0; k--) {
            if (parents[k][u] != -1 && parents[k][u] != parents[k][v]) {
                res = max(res, max_costs[k][u]);
                res = max(res, max_costs[k][v]);
                u = parents[k][u];
                v = parents[k][v];
            }
        }
        res = max(res, max_costs[0][u]);
        res = max(res, max_costs[0][v]);
        return res;
    }
};

struct Query {
    int idx, u, v, temp;
    Query() : idx(-1), u(-1), v(-1), temp(-1) {}
    Query(int idx, int u, int v) : idx(idx), u(u), v(v), temp(-1) {}
    bool operator<(const Query &other) const {
        return temp < other.temp;
    }
};

struct QueryRes {
    int temp, range;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i][0] >> edges[i][1] >> edges[i][2];
        edges[i][0]--;
        edges[i][1]--;
    }

    for (int i = 0; i < n - 1; i++) {
        edges.push_back({i, i + 1, (int)1e9});
    }
    m += n - 1;

    sort(edges.begin(), edges.end(), [](const array<int, 3> &a, const array<int, 3> &b) {
        return a[2] < b[2];
    });

    vector<vector<pii>> adj(n);
    Dsu dsu(n);
    for (auto &[u, v, cost] : edges) {
        if (dsu.find(u) != dsu.find(v)) {
            dsu.unite(u, v);
            adj[u].push_back({v, cost});
            adj[v].push_back({u, cost});
        }
    }

    Tree tree(adj);

    int q;
    cin >> q;
    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        queries[i] = Query(i, u, v);
    }

    for (auto &query : queries) {
        query.temp = tree.query(query.u, query.v);
    }

    sort(queries.begin(), queries.end());
    vector<QueryRes> results(q);
    dsu = Dsu(n);
    for (int i = 0, j = 0; i < q; i++) {
        while (j < m && edges[j][2] <= queries[i].temp) {
            dsu.unite(edges[j][0], edges[j][1]);
            j++;
        }
        results[queries[i].idx] = {queries[i].temp, dsu.get_size(queries[i].u)};
    }

    for (auto &[temp, range] : results) {
        if (temp == 1e9) {
            cout << -1 << "\n";
        } else {
            cout << temp << " " << range << "\n";
        }
    }

    return 0;
}