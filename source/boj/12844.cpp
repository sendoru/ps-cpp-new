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
    vector<ll> data, lazy;

    LazySeg(int n) {
        _n = 1;
        while (_n < n) {
            _n <<= 1;
        }
        data.assign(2 * _n, 0);
        lazy.assign(2 * _n, 0);
    }

    LazySeg(const vector<ll> &v) {
        int n = v.size();
        _n = 1;
        while (_n < n) {
            _n <<= 1;
        }
        data.assign(2 * _n, 0);
        lazy.assign(2 * _n, 0);
        for (int i = 0; i < n; i++) {
            data[i + _n] = v[i];
        }
        for (int i = _n - 1; i >= 1; i--) {
            data[i] = data[2 * i] ^ data[2 * i + 1];
        }
    }

    void prop(int node, int l, int r) {
        if (lazy[node] != 0) {
            if ((r - l) % 2 == 1) {
                data[node] ^= lazy[node];
            }
            if (r - l > 1) {
                lazy[2 * node] ^= lazy[node];
                lazy[2 * node + 1] ^= lazy[node];
            }
            lazy[node] = 0;
        }
    }

    void update(int l, int r, ll val) {
        update(1, 0, _n, l, r, val);
    }

    void update(int node, int nl, int nr, int l, int r, ll val) {
        prop(node, nl, nr);
        if (nr <= l || r <= nl) {
            return;
        }
        if (l <= nl && nr <= r) {
            lazy[node] ^= val;
            prop(node, nl, nr);
            return;
        }
        int mid = (nl + nr) / 2;
        update(2 * node, nl, mid, l, r, val);
        update(2 * node + 1, mid, nr, l, r, val);
        data[node] = data[2 * node] ^ data[2 * node + 1];
    }

    ll query(int l, int r) {
        return query(1, 0, _n, l, r);
    }

    ll query(int node, int nl, int nr, int l, int r) {
        prop(node, nl, nr);
        if (nr <= l || r <= nl) {
            return 0;
        }
        if (l <= nl && nr <= r) {
            return data[node];
        }
        int mid = (nl + nr) / 2;
        return query(2 * node, nl, mid, l, r) ^ query(2 * node + 1, mid, nr, l, r);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    LazySeg seg(a);

    int q;
    cin >> q;
    while (q--) {
        int qt;
        cin >> qt;
        if (qt == 1) {
            int l, r, x;
            cin >> l >> r >> x;
            seg.update(l, r + 1, x);
        } else if (qt == 2) {
            int l, r;
            cin >> l >> r;
            cout << seg.query(l, r + 1) << '\n';
        }
    }

    return 0;
}