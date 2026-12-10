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

ld dist_sq(pld a, pld b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

// assuming no three points are collinear
optional<pld> line_intersection(pld a1, pld a2, pld b1, pld b2) {
    pld a_vec = {a2.x - a1.x, a2.y - a1.y};
    pld b_vec = {b2.x - b1.x, b2.y - b1.y};
    ld cross = a_vec.x * b_vec.y - a_vec.y * b_vec.x;

    if (cross == 0) {
        return nullopt;
    }

    ld t = ((b1.x - a1.x) * b_vec.y - (b1.y - a1.y) * b_vec.x) / cross;
    if (t < 0 || t > 1) {
        return nullopt;
    }
    ld u = ((b1.x - a1.x) * a_vec.y - (b1.y - a1.y) * a_vec.x) / cross;
    if (u < 0 || u > 1) {
        return nullopt;
    }
    return pld{a1.x + t * a_vec.x, a1.y + t * a_vec.y};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, m;
    cin >> n >> m;

    vector<pld> a_pts(n), b_pts(m);
    for (int i = 0; i < n; i++) {
        cin >> a_pts[i].x >> a_pts[i].y;
    }
    for (int i = 0; i < m; i++) {
        cin >> b_pts[i].x >> b_pts[i].y;
    }

    vector<pld> int_pts;

    // a_ptr included in b
    for (int i = 0; i < n; i++) {
        pld a1 = a_pts[i];
        a1.x += 1e-9;
        pld a2 = {a1.x, 1e9};
        int cross_cnt = 0;
        for (int j = 0; j < m; j++) {
            pld b1 = b_pts[j];
            pld b2 = b_pts[(j + 1) % m];
            if (line_intersection(a1, a2, b1, b2).has_value()) {
                cross_cnt++;
            }
        }
        if (cross_cnt % 2 == 1) {
            int_pts.push_back(a_pts[i]);
        }
    }

    // b_ptr included in a
    for (int i = 0; i < m; i++) {
        pld b1 = b_pts[i];
        b1.x += 1e-9;
        pld b2 = {b1.x, 1e9};
        int cross_cnt = 0;
        for (int j = 0; j < n; j++) {
            pld a1 = a_pts[j];
            pld a2 = a_pts[(j + 1) % n];
            if (line_intersection(b1, b2, a1, a2).has_value()) {
                cross_cnt++;
            }
        }
        if (cross_cnt % 2 == 1) {
            int_pts.push_back(b_pts[i]);
        }
    }

    // a edge intersect b edge
    for (int i = 0; i < n; i++) {
        pld a1 = a_pts[i];
        pld a2 = a_pts[(i + 1) % n];
        for (int j = 0; j < m; j++) {
            pld b1 = b_pts[j];
            pld b2 = b_pts[(j + 1) % m];
            auto intersection = line_intersection(a1, a2, b1, b2);
            if (intersection.has_value()) {
                int_pts.push_back(intersection.value());
            }
        }
    }

    if (int_pts.empty()) {
        cout << "0.0\n";
        return 0;
    }

    pld center = {0, 0};
    for (auto [x, y] : int_pts) {
        center.x += x;
        center.y += y;
    }

    center.x /= int_pts.size();
    center.y /= int_pts.size();

    sort(int_pts.begin(), int_pts.end(), [&](pld a, pld b) {
        ld angle_a = atan2(a.y - center.y, a.x - center.x);
        ld angle_b = atan2(b.y - center.y, b.x - center.x);
        return angle_a < angle_b;
    });

    ld ans = 0.0;
    for (int i = 0; i < int_pts.size(); i++) {
        pld p1 = int_pts[i];
        pld p2 = int_pts[(i + 1) % int_pts.size()];
        ans += (p1.x * p2.y - p1.y * p2.x);
    }

    cout << fixed << setprecision(12) << abs(ans) / 2.0 << "\n";

    return 0;
}