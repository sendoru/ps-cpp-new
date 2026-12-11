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
    vector<int> roots, sizes;

    Dsu(int n) : n(n) {
        roots.resize(n);
        iota(roots.begin(), roots.end(), 0);
        sizes.resize(n, 1);
    }

    int find(int u) {
        if (roots[u] == u) {
            return u;
        }
        return roots[u] = find(roots[u]);
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) {
            return;
        }
        if (sizes[u] < sizes[v]) {
            swap(u, v);
        }
        roots[v] = u;
        sizes[u] += sizes[v];
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> roots(n + 1);
    vector<vector<int>> queries(q + n - 1);
    roots[1] = 1;
    for (int i = 2; i <= n; i++) {
        cin >> roots[i];
    }

    for (int i = 0; i < q + n - 1; i++) {
        int qt;
        cin >> qt;
        if (qt == 0) {
            queries[i].resize(2);
            queries[i][0] = qt;
            cin >> queries[i][1];
        } else {
            queries[i].resize(3);
            queries[i][0] = qt;
            cin >> queries[i][1] >> queries[i][2];
        }
    }

    reverse(queries.begin(), queries.end());
    Dsu dsu(n + 1);
    vector<bool> ans;
    for (int i = 0; i < q + n - 1; i++) {
        int qt = queries[i][0];
        if (qt == 0) {
            dsu.unite(queries[i][1], roots[queries[i][1]]);
        } else {
            ans.push_back(dsu.find(queries[i][1]) == dsu.find(queries[i][2]));
        }
    }

    reverse(ans.begin(), ans.end());
    for (auto a : ans) {
        cout << (a ? "YES" : "NO") << "\n";
    }

    return 0;
}