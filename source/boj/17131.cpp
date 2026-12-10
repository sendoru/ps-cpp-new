// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

#define x first
#define y second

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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<pii> pts(n);
    for (int i = 0; i < n; i++) {
        cin >> pts[i].x >> pts[i].y;
        pts[i].x += 2e5;
        pts[i].y += 2e5;
    }

    SegTree seg(4e5 + 10);
    sort(pts.begin(), pts.end(), [](pii a, pii b) {
        return a.y > b.y;
    });

    ll ans = 0;
    int pt_idx = 0;
    for (int y = 4e5; y >= 0; y--) {
        int pt_idx_copy = pt_idx;
        while (pt_idx_copy < n && pts[pt_idx_copy].y == y) {
            ans += seg.query(0, pts[pt_idx_copy].x) * seg.query(pts[pt_idx_copy].x + 1, 4e5 + 1);
            ans %= MOD1;
            pt_idx_copy++;
        }
        while (pt_idx < n && pts[pt_idx].y == y) {
            seg.update(pts[pt_idx].x, seg.query(pts[pt_idx].x) + 1);
            pt_idx++;
        }
    }

    cout << ans;

    return 0;
}