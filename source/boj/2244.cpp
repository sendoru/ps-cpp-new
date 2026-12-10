// #include "atcoder/all"
#pragma GCC optimize("O3")
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef pair<ld, ld> pld;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

#define x first
#define y second

int ccw(pll a, pll b, pll c) {
    ll res = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (res > 0)
        return 1;
    else if (res < 0)
        return -1;
    else
        return 0;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<pll> a(n), b(m);
    for (int i = 0; i < n; i++) {
        cin >> a[i].x >> a[i].y;
    }
    for (int i = 0; i < m; i++) {
        cin >> b[i].x >> b[i].y;
    }

    vector<pll> minko_sum;
    minko_sum.reserve(n * m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            minko_sum.push_back({a[i].x + b[j].x, a[i].y + b[j].y});
        }
    }

    sort(minko_sum.begin(), minko_sum.end());
    minko_sum.erase(unique(minko_sum.begin(), minko_sum.end()), minko_sum.end());
    sort(minko_sum.begin() + 1, minko_sum.end(), [&](pll a, pll b) {
        int res = ccw(minko_sum[0], a, b);
        if (res == 0) {
            return a < b;
        }
        return res > 0;
    });

    vector<pll> hull;
    hull.push_back(minko_sum[0]);
    hull.push_back(minko_sum[1]);
    for (int i = 2; i < minko_sum.size(); i++) {
        while (hull.size() >= 2) {
            pll a = hull[hull.size() - 2];
            pll b = hull[hull.size() - 1];
            pll c = minko_sum[i];
            if (ccw(a, b, c) < 0) {
                hull.pop_back();
            } else {
                break;
            }
        }
        hull.push_back(minko_sum[i]);
    }

    // remove collinear points
    vector<pll> cleaned;
    cleaned.push_back(hull[0]);
    cleaned.push_back(hull[1]);
    for (int i = 2; i < hull.size(); i++) {
        while (cleaned.size() >= 2) {
            pll a = cleaned[cleaned.size() - 2];
            pll b = cleaned[cleaned.size() - 1];
            pll c = hull[i];
            if (ccw(a, b, c) == 0) {
                cleaned.pop_back();
            } else {
                break;
            }
        }
        cleaned.push_back(hull[i]);
    }
    cout << cleaned.size() << "\n";
    for (auto [x, y] : cleaned) {
        cout << x << " " << y << "\n";
    }

    return 0;
}