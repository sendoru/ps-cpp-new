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

    int n;
    cin >> n;
    vector<array<ll, 3>> abp(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 3; j++) {
            cin >> abp[i][j];
        }
        abp[i][0]--;
        abp[i][1]--;
    }

    sort(abp.begin(), abp.end());
    vector<bool> visited(n);
    ll ans = 0;

    for (int i = 0; i < n; i++) {
        if (visited[i]) {
            continue;
        }
        vector<ll> ps;
        int j = i;
        while (!visited[j]) {
            visited[j] = true;
            ps.push_back(abp[j][2]);
            j = abp[j][1];
        }

        if (ps.size() == 1) {
            ans += ps[0];
            continue;
        }

        ll cur_ans;
        vector<array<ll, 2>> dp(ps.size());
        dp[0][0] = 1e18;
        dp[0][1] = ps[0];
        for (int i = 1; i < ps.size(); i++) {
            dp[i][0] = dp[i - 1][1];
            dp[i][1] = min(dp[i - 1][0], dp[i - 1][1]) + ps[i];
        }
        cur_ans = min(dp.back()[0], dp.back()[1]);

        dp[0][0] = ps.back();
        dp[0][1] = ps.back() + ps[0];
        for (int i = 1; i < ps.size() - 1; i++) {
            dp[i][0] = dp[i - 1][1];
            dp[i][1] = min(dp[i - 1][0], dp[i - 1][1]) + ps[i];
        }
        cur_ans = min(cur_ans, min(dp[ps.size() - 2][0], dp[ps.size() - 2][1]));

        ans += cur_ans;
    }

    cout << ans;
    return 0;
}