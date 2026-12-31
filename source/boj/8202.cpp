// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ll modpow(ll b, ll e, ll mod) {
    ll res = 1;
    while (e > 0) {
        if (e & 1)
            res = (res * b) % mod;
        b = (b * b) % mod;
        e >>= 1;
    }
    return res;
}

ll modinv(ll a, ll mod) {
    return modpow(a, mod - 2, mod);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<ll> facts(10000);
    vector<ll> inv_facts(10000);
    facts[0] = 1;
    for (int i = 1; i < 10000; i++) {
        facts[i] = (facts[i - 1] * i) % MOD1;
    }
    inv_facts[9999] = modinv(facts[9999], MOD1);
    for (int i = 9998; i >= 0; i--) {
        inv_facts[i] = (inv_facts[i + 1] * (i + 1)) % MOD1;
    }

    int n;
    cin >> n;
    vector<ll> deg(n);
    vector<ll> deg_cnt(n);
    for (int i = 0; i < n; i++) {
        cin >> deg[i];
        deg_cnt[deg[i]]++;
        for (int j = 0; j < deg[i]; j++) {
            int x;
            cin >> x;
        }
    }

    sort(deg.begin(), deg.end(), greater<ll>());
    ll m = accumulate(deg.begin(), deg.end(), 0LL) / 2;

    ll ans = 0;
    ll deg_sum = 0, node_cnt = 0, cur_deg_node_cnt = 0;

    for (int i = 0; i < n; i++) {
        deg_sum += deg[i];
        node_cnt++;
        if (i != 0 && deg[i] == deg[i - 1]) {
            cur_deg_node_cnt++;
        } else {
            cur_deg_node_cnt = 1;
        }
        if (i == n - 1) {
            break;
        }
        if (deg_sum == m + node_cnt * (node_cnt - 1) / 2) {
            ll ways = facts[deg_cnt[deg[i]]];
            ways = (ways * inv_facts[cur_deg_node_cnt]) % MOD1;
            ways = (ways * inv_facts[deg_cnt[deg[i]] - cur_deg_node_cnt]) % MOD1;
            ans = (ans + ways);
        }
    }

    cout << ans;

    return 0;
}