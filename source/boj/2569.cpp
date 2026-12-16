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
    vector<pll> v(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i].first;
        v[i].second = i;
    }

    sort(v.begin(), v.end());

    vector<int> nxt(n);
    for (int i = 0; i < n; i++) {
        nxt[i] = v[i].second;
    }

    ll ans = 0;
    ll all_min = v[0].first;
    vector<bool> visited(n, false);
    for (int i = 0; i < n; i++) {
        if (visited[i]) {
            continue;
        }

        vector<ll> cycle;
        int cur = i;
        while (!visited[cur]) {
            visited[cur] = true;
            cycle.push_back(v[cur].first);
            cur = nxt[cur];
        }

        if (cycle.size() == 1) {
            continue;
        }

        ll cycle_sum = accumulate(cycle.begin(), cycle.end(), 0LL);
        ll cycle_min = *min_element(cycle.begin(), cycle.end());
        ll cycle_size = cycle.size();

        ll min1 = cycle_min * (cycle_size - 2) + cycle_sum;
        ll min2 = all_min * (cycle_size + 1) + cycle_sum + cycle_min;

        ans += min(min1, min2);
    }

    cout << ans;

    return 0;
}