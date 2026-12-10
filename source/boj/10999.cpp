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
    int n;
    vector<ll> tree, lazy;

    LazySeg(int n) {
        this->n = 1;
        while (this->n < n) {
            this->n *= 2;
        }
        tree.assign(this->n * 2, 0);
        lazy.assign(this->n * 2, 0);
    }

    LazySeg(vector<ll> &v) {
        n = 1;
        while (n < v.size()) {
            n *= 2;
        }
        tree.assign(n * 2, 0);
        lazy.assign(n * 2, 0);

        for (int i = 0; i < v.size(); i++) {
            tree[i + n] = v[i];
        }

        for (int i = n - 1; i >= 1; i--) {
            tree[i] = tree[i * 2] + tree[i * 2 + 1];
        }
    }

    void propagate(int node, int s, int e) {
        if (lazy[node] == 0) {
            return;
        }
        tree[node] += (e - s) * lazy[node];
        if (e - s > 1) {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }

    void update(int node, int s, int e, int l, int r, ll diff) {
        propagate(node, s, e);
        if (r <= s || e <= l) {
            return;
        }
        if (l <= s && e <= r) {
            lazy[node] += diff;
            propagate(node, s, e);
            return;
        }
        int m = (s + e) / 2;
        update(node * 2, s, m, l, r, diff);
        update(node * 2 + 1, m, e, l, r, diff);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    void update(int l, int r, ll diff) {
        update(1, 0, n, l, r, diff);
    }

    ll query(int l, int r) {
        return query(1, 0, n, l, r);
    }

    ll query(int node, int s, int e, int l, int r) {
        propagate(node, s, e);
        if (r <= s || e <= l) {
            return 0;
        }
        if (l <= s && e <= r) {
            return tree[node];
        }
        int m = (s + e) / 2;
        return query(node * 2, s, m, l, r) + query(node * 2 + 1, m, e, l, r);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, m, k;
    cin >> n >> m >> k;

    m += k;
    vector<ll> v(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
    }

    LazySeg seg(v);
    while (m--) {
        ll qt;
        cin >> qt;
        if (qt == 1) {
            ll l, r, diff;
            cin >> l >> r >> diff;
            seg.update(l, r + 1, diff);
        } else {
            ll l, r;
            cin >> l >> r;
            cout << seg.query(l, r + 1) << "\n";
        }
    }

    return 0;
}