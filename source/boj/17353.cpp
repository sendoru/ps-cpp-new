// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct LazySeg {
    int _n;
    vector<ll> tree;
    vector<pll> lazy;

    LazySeg(int n) {
        _n = 1;
        while (_n < n)
            _n *= 2;
        tree.resize(2 * _n, 0);
        lazy.resize(2 * _n, {0, 0});
    }

    LazySeg(const vector<ll> &v) {
        _n = 1;
        while (_n < v.size())
            _n *= 2;
        tree.resize(2 * _n, 0);
        lazy.resize(2 * _n, {0, 0});
        for (int i = 0; i < v.size(); i++) {
            tree[_n + i] = v[i];
        }
        for (int i = _n - 1; i > 0; i--) {
            tree[i] = tree[2 * i] + tree[2 * i + 1];
        }
    }

    void prop(int node, int l, int r) {
        if (lazy[node] != make_pair(0LL, 0LL)) {
            ll len = r - l + 1;
            ll last_val = lazy[node].first + (len - 1) * lazy[node].second;
            tree[node] += (lazy[node].first + last_val) * len / 2;
            if (l != r) {
                lazy[2 * node].first += lazy[node].first;
                lazy[2 * node].second += lazy[node].second;
                lazy[2 * node + 1].first += lazy[node].first + (len / 2) * lazy[node].second;
                lazy[2 * node + 1].second += lazy[node].second;
            }
            lazy[node] = {0, 0};
        }
    }

    void update(int l, int r) {
        update(1, 0, _n - 1, l, r, 1);
    }

    void update(int node, int nl, int nr, int l, int r, ll val) {
        prop(node, nl, nr);
        if (nr < l || r < nl)
            return;
        if (l <= nl && nr <= r) {
            lazy[node].first += val;
            lazy[node].second += 1;
            prop(node, nl, nr);
            return;
        }
        int mid = (nl + nr) / 2;
        update(2 * node, nl, mid, l, r, val);
        update(2 * node + 1, mid + 1, nr, l, r, val + max(0, mid - max(nl, l) + 1));
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    ll query(int l, int r) {
        return query(1, 0, _n - 1, l, r);
    }

    ll query(int node, int nl, int nr, int l, int r) {
        prop(node, nl, nr);
        if (nr < l || r < nl)
            return 0;
        if (l <= nl && nr <= r)
            return tree[node];
        int mid = (nl + nr) / 2;
        return query(2 * node, nl, mid, l, r) + query(2 * node + 1, mid + 1, nr, l, r);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> v(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    LazySeg seg(v);
    int q;
    cin >> q;
    while (q--) {
        int qt;
        cin >> qt;
        if (qt == 1) {
            int l, r;
            cin >> l >> r;
            l--;
            r--;
            seg.update(l, r);
        } else {
            int idx;
            cin >> idx;
            idx--;
            cout << seg.query(idx, idx) << "\n";
        }
    }

    return 0;
}