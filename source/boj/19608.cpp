// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ll modpow(ll a, ll b, ll m) {
    ll res = 1;
    while (b) {
        if (b & 1)
            res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s, t;
    cin >> s >> t;

    int s_len = s.length();
    array<ll, 26> s_cnt = {0}, t_cnt = {0};
    for (char c : s) {
        s_cnt[c - 'a']++;
    }

    set<pll> hashes;
    pll hash = {0, 0};
    for (int i = 0; i < s_len; i++) {
        t_cnt[t[i] - 'a']++;
        hash.first = (hash.first * 37 + (t[i] - 'a')) % MOD9;
        hash.second = (hash.second * 41 + (t[i] - 'a')) % MOD1;
    }

    for (int l = 0, r = s_len; r <= t.length(); l++, r++) {
        if (s_cnt == t_cnt) {
            hashes.insert(hash);
        }
        if (r < t.length()) {
            hash.first = (hash.first * 37 + (t[r] - 'a')) % MOD9;
            hash.first = (hash.first - modpow(37, s_len, MOD9) * (t[l] - 'a') % MOD9 + MOD9) % MOD9;
            hash.second = (hash.second * 41 + (t[r] - 'a')) % MOD1;
            hash.second = (hash.second - modpow(41, s_len, MOD1) * (t[l] - 'a') % MOD1 + MOD1) % MOD1;
            t_cnt[t[l] - 'a']--;
            t_cnt[t[r] - 'a']++;
        }
    }

    cout << hashes.size();

    return 0;
}