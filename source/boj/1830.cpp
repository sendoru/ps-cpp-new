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

int ccw(pll a, pll b, pll c) {
    ll cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cross > 0)
        return 1;
    if (cross == 0)
        return 0;
    return -1;
}

int ccw4(pll a1, pll a2, pll b1, pll b2) {
    pll a = {a2.x - a1.x, a2.y - a1.y};
    pll b = {b2.x - b1.x, b2.y - b1.y};
    ll cross = a.x * b.y - a.y * b.x;
    if (cross > 0)
        return 1;
    if (cross == 0)
        return 0;
    return -1;
}

vector<pll> get_convex_hull(vector<pll> &v) {
    int n = v.size();
    sort(v.begin(), v.end());
    sort(v.begin() + 1, v.end(), [&](pll a, pll b) {
        int ccw_val = ccw(v[0], a, b);
        if (ccw_val == 0)
            return a < b;
        return ccw_val > 0;
    });
    vector<pll> hull;
    for (int i = 0; i < n; i++) {
        while (hull.size() >= 2) {
            pll a = hull[hull.size() - 2];
            pll b = hull[hull.size() - 1];
            if (ccw(a, b, v[i]) <= 0) {
                hull.pop_back();
            } else {
                break;
            }
        }
        hull.push_back(v[i]);
    }

    return hull;
}

ll l2_min_dist(vector<pll> &v) {
    int n = v.size();
    sort(v.begin(), v.end());
    ll ans = dist_sq(v[0], v[1]);
    auto cmp_y = [](pll a, pll b) { return a.y == b.y ? a.x < b.x : a.y < b.y; };
    set<pll, decltype(cmp_y)> s;
    s.insert(v[0]);
    s.insert(v[1]);
    int left = 0;
    for (int i = 2; i < n; i++) {
        pll p = v[i];
        while (left < i && (p.x - v[left].x) * (p.x - v[left].x) > ans) {
            s.erase(v[left]);
            left++;
        }
        ll d = (ll)sqrt((double)ans) + 1;
        auto lower = s.lower_bound({-1e9, p.y - d});
        auto upper = s.upper_bound({1e9, p.y + d});
        for (auto it = lower; it != upper; it++) {
            ans = min(ans, dist_sq(p, *it));
        }
        s.insert(p);
    }

    return ans;
}

ll l2_max_dist(vector<pll> &v) {
    auto hull = get_convex_hull(v);
    int n = hull.size();
    if (n == 2) {
        return dist_sq(hull[0], hull[1]);
    }
    ll ans = 0;
    for (int i = 0, j = 1; i < n; i++) {
        while (ccw4(hull[i], hull[(i + 1) % n], hull[j], hull[(j + 1) % n]) > 0) {
            j = (j + 1) % n;
        }
        ans = max(ans, dist_sq(hull[i], hull[j]));
    }
    return ans;
}

ll linf_min_dist(vector<pll> &v) {
    int n = v.size();
    sort(v.begin(), v.end());
    ll ans = max(abs(v[0].x - v[1].x), abs(v[0].y - v[1].y));
    auto cmp_y = [](pll a, pll b) { return a.y == b.y ? a.x < b.x : a.y < b.y; };
    set<pll, decltype(cmp_y)> s;
    s.insert(v[0]);
    s.insert(v[1]);
    int left = 0;
    for (int i = 2; i < n; i++) {
        pll p = v[i];
        while (left < i && abs(p.x - v[left].x) > ans) {
            s.erase(v[left]);
            left++;
        }
        ll d = ans;
        auto lower = s.lower_bound({-1e9, p.y - d});
        auto upper = s.upper_bound({1e9, p.y + d});
        for (auto it = lower; it != upper; it++) {
            ans = min(ans, max(abs(p.x - it->x), abs(p.y - it->y)));
        }
        s.insert(p);
    }

    return ans;
}

ll linf_max_dist(vector<pll> &v) {
    ll min_x = 1e9, max_x = -1e9, min_y = 1e9, max_y = -1e9;
    for (auto p : v) {
        min_x = min(min_x, p.x);
        max_x = max(max_x, p.x);
        min_y = min(min_y, p.y);
        max_y = max(max_y, p.y);
    }
    return max(max_x - min_x, max_y - min_y);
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

    vector<pll> l1_to_linf(n);
    for (int i = 0; i < n; i++) {
        l1_to_linf[i] = {v[i].x + v[i].y, v[i].x - v[i].y};
    }

    cout << l2_max_dist(v) << '\n';
    cout << l2_min_dist(v) << '\n';

    cout << linf_max_dist(l1_to_linf) << '\n';
    cout << linf_min_dist(l1_to_linf) << '\n';

    cout << linf_max_dist(v) << '\n';
    cout << linf_min_dist(v) << '\n';

    return 0;
}