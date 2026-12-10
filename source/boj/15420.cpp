// #include "atcoder/all"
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

int ccw4(pll a, pll b, pll c, pll d) {
    d.x += a.x - c.x;
    d.y += a.y - c.y;
    return ccw(a, b, d);
}

ll dist_sq(pll a, pll b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

ld pt_to_line_dist(pll p, pll a, pll b) {
    ld A = b.y - a.y;
    ld B = a.x - b.x;
    ld C = b.x * a.y - a.x * b.y;
    return abs(A * p.x + B * p.y + C) / sqrt(A * A + B * B);
}

int solve() {

    ll n, r;
    cin >> n >> r;

    vector<pll> pts(n);
    for (int i = 0; i < n; i++) {
        cin >> pts[i].x >> pts[i].y;
    }

    if (n == 2) {
        cout << pts[0].x << " " << pts[0].y << " " << pts[1].x << " " << pts[1].y << "\n";
        return 0;
    }

    vector<pll> hull;
    sort(pts.begin(), pts.end());
    sort(pts.begin() + 1, pts.end(), [&](pll a, pll b) {
        int res = ccw(pts[0], a, b);
        if (res == 0) {
            return a < b;
        }
        return res > 0;
    });
    hull.push_back(pts[0]);
    hull.push_back(pts[1]);
    for (int i = 2; i < n; i++) {
        while (hull.size() >= 2) {
            pll p1 = hull[hull.size() - 2];
            pll p2 = hull[hull.size() - 1];
            pll p3 = pts[i];

            if (ccw(p1, p2, p3) > 0) {
                break;
            }
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }

    int hull_size = hull.size();
    ld min_dist = 1e18;
    for (int i = 0, j = 1; i < hull_size; i++) {
        ld cur_max_dist = 0;
        while (ccw4(hull[i], hull[(i + 1) % hull_size], hull[j], hull[(j + 1) % hull_size]) > 0) {
            ld cur_dist = pt_to_line_dist(hull[j], hull[i], hull[(i + 1) % hull_size]);
            cur_max_dist = max(cur_max_dist, cur_dist);
            j = (j + 1) % hull_size;
        }
        ld cur_dist = pt_to_line_dist(hull[j], hull[i], hull[(i + 1) % hull_size]);
        cur_max_dist = max(cur_max_dist, cur_dist);
        min_dist = min(min_dist, cur_max_dist);
    }

    cout << fixed << setprecision(12) << min_dist << "\n";

    return 0;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}