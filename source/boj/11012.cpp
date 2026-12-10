// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct SegTree {
    int _n;
    vector<ll> tree;

    SegTree(int n) {
        _n = 1;
        while (_n < n)
            _n *= 2;
        tree.assign(2 * _n, 0);
    }

    void update(int idx, ll val) {
        idx += _n;
        tree[idx] = val;
        while (idx > 1) {
            idx /= 2;
            tree[idx] = tree[2 * idx] + tree[2 * idx + 1];
        }
    }

    ll query(int l, int r) {
        l += _n;
        r += _n;
        ll res = 0;
        while (l < r) {
            if (l % 2 == 1)
                res += tree[l++];
            if (r % 2 == 1)
                res += tree[--r];
            l /= 2;
            r /= 2;
        }
        return res;
    }

    ll query(int idx) {
        return tree[idx + _n];
    }

    ll prod_all() {
        return tree[1];
    }
};

struct Query {
    int idx, sign, l, r, y;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        SegTree seg(1e5 + 10);
        vector<vector<int>> points(1e5 + 10);
        for (int i = 0; i < n; i++) {
            int x, y;
            cin >> x >> y;
            points[y].push_back(x);
        }

        vector<Query> queries;
        vector<ll> ans(m);
        for (int i = 0; i < m; i++) {
            int x1, x2, y1, y2;
            cin >> x1 >> x2 >> y1 >> y2;
            queries.push_back({i, 1, x1, x2 + 1, y2});
            if (y2 > 0) {
                queries.push_back({i, -1, x1, x2 + 1, y1 - 1});
            }
        }

        sort(queries.begin(), queries.end(), [](const Query &a, const Query &b) {
            return a.y < b.y;
        });

        for (int y = 0, q_idx = 0; y <= 1e5; y++) {
            for (int x : points[y]) {
                seg.update(x, seg.query(x) + 1);
            }
            while (q_idx < queries.size() && queries[q_idx].y == y) {
                Query &q = queries[q_idx];
                ans[q.idx] += q.sign * seg.query(q.l, q.r);
                q_idx++;
            }
        }

        cout << accumulate(ans.begin(), ans.end(), 0LL) << "\n";
    }

    return 0;
}