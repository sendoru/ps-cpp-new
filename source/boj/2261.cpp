// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

#define x first
#define y second

ll dist_sq(pll a, pll b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<pll> v(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i].x >> v[i].y;
    }
    sort(v.begin(), v.end());
    ll ans = dist_sq(v[0], v[1]);
    auto cmp_y = [](pll a, pll b) { return a.y < b.y; };
    multiset<pll, decltype(cmp_y)> s(cmp_y);
    s.insert(v[0]);
    s.insert(v[1]);
    int left = 0;
    for (int i = 2; i < n; i++) {
        pll p = v[i];
        while (left < i && (p.x - v[left].x) * (p.x - v[left].x) > ans) {
            s.erase(v[left]);
            left++;
        }
        ll d = (ll)sqrt((double)ans) + 2;
        auto lower = s.lower_bound(pll(-1e9, p.y - d));
        auto upper = s.upper_bound(pll(1e9, p.y + d));
        for (auto it = lower; it != upper; it++) {
            ans = min(ans, dist_sq(p, *it));
        }
        s.insert(p);
    }

    cout << ans;

    return 0;
}