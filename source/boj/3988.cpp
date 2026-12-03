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

    int n, k;
    cin >> n >> k;
    k = n - k;

    vector<int> v(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    sort(v.begin(), v.end());

    multiset<int> diffs;
    deque<int> window;
    for (int i = 0; i < k; i++) {
        window.push_back(v[i]);
        if (i >= 1) {
            diffs.insert(abs(window[i] - window[i - 1]));
        }
    }

    int ans = *diffs.begin() + (window.back() - window[0]);
    for (int i = k; i < n; i++) {
        diffs.erase(diffs.find(abs(window[0] - window[1])));
        window.pop_front();

        window.push_back(v[i]);
        diffs.insert(abs(window.back() - window[window.size() - 2]));

        ans = min(ans, *diffs.begin() + (window.back() - window[0]));
    }

    cout << ans;
    return 0;
}