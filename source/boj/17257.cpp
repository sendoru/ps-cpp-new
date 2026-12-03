// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;
const ll MOD = (ll)1e9 + 9;

ll modpow(ll b, ll e, ll m) {
    ll res = 1;
    while (e) {
        if (e & 1)
            res = res * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return res;
}

ll modinv(ll a, ll m) {
    return modpow(a, m - 2, m);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, y;
    cin >> n >> y;

    ll y_copy = y;

    map<ll, ll> factors_map;
    for (ll i = 2; i * i <= y_copy; i++) {
        while (y_copy % i == 0) {
            factors_map[i]++;
            y_copy /= i;
        }
    }

    if (y_copy > 1) {
        factors_map[y_copy]++;
    }

    vector<ll> factors;
    for (auto &[p, e] : factors_map) {
        factors.push_back(p);
    }
    vector<ll> inv_factors;
    for (auto &p : factors) {
        inv_factors.push_back(modinv(p, MOD));
    }

    ll factor_cnt = factors.size();

    vector<ll> denoms((1 << factor_cnt), 1);
    vector<int> signs((1 << factor_cnt), 1);
    for (ll mask = 0; mask < (1 << factor_cnt); mask++) {
        ll denom = 1;
        for (int i = 0; i < factor_cnt; i++) {
            if ((mask >> i) & 1) {
                denom = denom * inv_factors[i] % MOD;
            }
        }
        denoms[mask] = denom;
        signs[mask] = (__builtin_popcount(mask) % 2 == 0) ? 1 : -1;
    }

    vector<ll> subset_probs = denoms;

    ll ans = 0;
    for (ll len = 1; len <= n; len++) {
        ll cnt = n - len + 1;
        ll prob = 0;
        for (ll mask = 0; mask < (1 << factor_cnt); mask++) {
            prob = (prob + signs[mask] * subset_probs[mask] + MOD) % MOD;
            subset_probs[mask] = subset_probs[mask] * denoms[mask] % MOD;
        }
        ans = (ans + cnt * prob % MOD) % MOD;
    }

    ans = ans * modpow(y, n, MOD) % MOD;
    cout << ans;

    return 0;
}