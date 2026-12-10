// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ll solve(ll d, ll p, ll q) {
    if (p > q) {
        swap(p, q);
    }

    ll pq_gcd = gcd(p, q);
    if (d > p * q) {
        return pq_gcd * ((d + pq_gcd - 1) / pq_gcd);
    }

    ll ans = 1e18;
    for (ll q_cnt = 0; q_cnt <= (d + q - 1) / q; q_cnt++) {
        ll remain = d - q_cnt * q;
        ll p_cnt = max(0ll, (remain + p - 1) / p);
        ans = min(ans, p * p_cnt + q * q_cnt);
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll d, p, q;
    cin >> d >> p >> q;
    cout << solve(d, p, q);

    return 0;
}