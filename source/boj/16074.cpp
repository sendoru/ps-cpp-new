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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int h, w, q;
    cin >> h >> w >> q;
    vector<vector<int>> a(h, vector<int>(w));
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            cin >> a[i][j];
        }
    }

    vector<array<int, 3>> edges;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w - 1; j++) {
            edges.push_back({i * w + j, i * w + j + 1, max(a[i][j], a[i][j + 1])});
        }
    }
    for (int j = 0; j < w; j++) {
        for (int i = 0; i < h - 1; i++) {
            edges.push_back({i * w + j, (i + 1) * w + j, max(a[i][j], a[i + 1][j])});
        }
    }

    sort(edges.begin(), edges.end(), [](const array<int, 3> &e1, const array<int, 3> &e2) {
        return e1[2] < e2[2];
    });

    vector<vector<pii>> adj(h * w);
    Dsu dsu(h * w);
    for (auto &[u, v, cost] : edges) {
        if (dsu.find(u) != dsu.find(v)) {
            dsu.unite(u, v);
            adj[u].push_back({v, cost});
            adj[v].push_back({u, cost});
        }
    }

    Tree tree(adj);
    while (q--) {
        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;
        r1--;
        c1--;
        r2--;
        c2--;
        int u = r1 * w + c1;
        int v = r2 * w + c2;
        int res;
        if (r1 == r2 && c1 == c2) {
            res = a[r1][c1];
        } else {
            res = tree.query(u, v);
        }
        cout << res << "\n";
    }

    return 0;
}