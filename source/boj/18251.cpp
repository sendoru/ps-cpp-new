// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ll kadane(const vector<ll> &v) {
    int n = v.size();
    vector<ll> dp(n);
    dp[0] = v[0];
    for (int i = 1; i < n; i++) {
        dp[i] = max(v[i], dp[i - 1] + v[i]);
    }
    return *max_element(dp.begin(), dp.end());
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> v(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
    }

    vector<bool> visited(n + 1, false);
    vector<ll> sorted;
    function<void(int, int, int, int)> dfs = [&](int cur, int d, int d_min, int d_max) {
        visited[cur] = true;
        int nxt = 2 * cur;
        if (nxt <= n && !visited[nxt]) {
            dfs(nxt, d + 1, d_min, d_max);
        }
        if (d >= d_min && d <= d_max) {
            sorted.push_back(v[cur]);
        }
        nxt = 2 * cur + 1;
        if (nxt <= n && !visited[nxt]) {
            dfs(nxt, d + 1, d_min, d_max);
        }
    };

    int depth = 0;
    while ((1 << depth) <= n) {
        depth++;
    }
    ll ans = -1e18;
    for (int d_min = 0; d_min < depth; d_min++) {
        for (int d_max = d_min; d_max < depth; d_max++) {
            sorted.clear();
            fill(visited.begin(), visited.end(), false);
            dfs(1, 0, d_min, d_max);
            ans = max(ans, kadane(sorted));
        }
    }

    cout << ans;

    return 0;
}