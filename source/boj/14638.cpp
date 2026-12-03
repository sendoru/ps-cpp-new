// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int d, k;
    cin >> d >> k;
    array<ll, 256> cnt = {
        0,
    };
    for (int i = 0; i < d; i++) {
        ll r, p;
        cin >> r >> p;
        cnt[r] = p;
    }

    vector<vector<ll>> pf_sum(256, vector<ll>(256, 0));

    for (ll i = 0; i < 256; i++) {
        pf_sum[i][0] = cnt[0] * i * i;
        for (ll j = 1; j < 256; j++) {
            pf_sum[i][j] = pf_sum[i][j - 1] + cnt[j] * (i - j) * (i - j);
        }
    }

    vector<vector<pll>> dp(k + 1, vector<pll>(256, {1e18, 1e18}));

    function<pll(ll, ll)> solve = [&](ll cnt, ll last) -> pll {
        if (dp[cnt][last].first != 1e18) {
            return dp[cnt][last];
        }
        if (cnt == 1) {
            return dp[cnt][last] = {pf_sum[last][last], pf_sum[last][255] - pf_sum[last][last]};
        }
        ll opt_val = 2e18;
        pll opt_res = {1e18, 1e18};
        for (ll pre_last = 0; pre_last <= last; pre_last++) {
            pll pre_res = solve(cnt - 1, pre_last);
            ll mid = (last + pre_last) / 2;
            ll before_last = pre_res.first + pf_sum[pre_last][mid] - pf_sum[pre_last][pre_last] + pf_sum[last][last] - pf_sum[last][mid];
            ll after_last = pf_sum[last][255] - pf_sum[last][last];
            if (before_last + after_last < opt_val) {
                opt_val = before_last + after_last;
                opt_res = {before_last, after_last};
            }
        }

        return dp[cnt][last] = opt_res;
    };

    ll ans = 1e18;
    for (ll i = 0; i < 256; i++) {
        pll res = solve(k, i);
        ans = min(ans, res.first + res.second);
    }

    cout << ans;

    return 0;
}