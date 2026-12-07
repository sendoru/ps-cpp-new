// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct Edge {
    ll s, e, w;
};

struct Dsu {
    vector<ll> roots, sizes;
    ll n;
    Dsu(ll n) : n(n) {
        roots.resize(n);
        sizes.resize(n, 1);
        for (ll i = 0; i < n; i++) {
            roots[i] = i;
        }
    }

    Dsu(ll n, vector<ll> &sizes) : n(n), sizes(sizes) {
        roots.resize(n);
        for (ll i = 0; i < n; i++) {
            roots[i] = i;
        }
    }

    ll find(ll x) {
        if (roots[x] == x) {
            return x;
        }
        return roots[x] = find(roots[x]);
    }

    void merge(ll x, ll y) {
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<ll> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        vector<Edge> edges(n - 1);
        for (int i = 0; i < n - 1; i++) {
            cin >> edges[i].s >> edges[i].e >> edges[i].w;
            edges[i].s--;
            edges[i].e--;
        }

        sort(edges.begin(), edges.end(), [](const Edge &e1, const Edge &e2) {
            return e1.w > e2.w;
        });

        Dsu dsu(n, a);
        ll ans = 0;
        for (auto [s, e, w] : edges) {
            ans += w * dsu.sizes[dsu.find(s)] * dsu.sizes[dsu.find(e)];
            dsu.merge(s, e);
        }
        cout << ans << "\n";
    }

    return 0;
}