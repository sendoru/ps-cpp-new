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

struct Frac {
    __int128_t num, den;

    Frac() : num(0), den(1) {}

    Frac(__int128_t num, __int128_t den) : num(num), den(den) {
        if (den < 0) {
            this->num = -this->num;
            this->den = -this->den;
        }
        __int128_t g = gcd(abs(this->num), abs(this->den));
        this->num /= g;
        this->den /= g;
    }

    Frac(__int128_t num) : num(num), den(1) {}

    bool operator<(const Frac &other) const {
        return num * other.den < other.num * den;
    }

    bool operator>(const Frac &other) const {
        return num * other.den > other.num * den;
    }

    bool operator==(const Frac &other) const {
        return num * other.den == other.num * den;
    }

    bool operator!=(const Frac &other) const {
        return num * other.den != other.num * den;
    }

    Frac operator-() const {
        return Frac(-num, den);
    }

    Frac operator+(const Frac &other) const {
        return Frac(num * other.den + other.num * den, den * other.den);
    }

    Frac operator-(const Frac &other) const {
        return Frac(num * other.den - other.num * den, den * other.den);
    }

    Frac operator*(const Frac &other) const {
        return Frac(num * other.num, den * other.den);
    }

    Frac operator/(const Frac &other) const {
        return Frac(num * other.den, den * other.num);
    }

    ld to_ld() const {
        return (ld)num / den;
    }
};

Frac abs(const Frac &f) {
    return Frac(abs(f.num), abs(f.den));
}

typedef pair<Frac, Frac> pff;

int ccw(pff a, pff b, pff c) {
    Frac res = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (res > 0)
        return 1;
    else if (res < 0)
        return -1;
    else
        return 0;
}

Frac dist_sq(pff a, pff b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

// assuming no three points are collinear
optional<pff> line_intersection(pff a1, pff a2, pff b1, pff b2) {
    pff a_vec = {a2.x - a1.x, a2.y - a1.y};
    pff b_vec = {b2.x - b1.x, b2.y - b1.y};

    Frac cross = a_vec.x * b_vec.y - a_vec.y * b_vec.x;
    if (abs(cross) == 0) {
        return nullopt;
    }

    Frac t = ((b1.x - a1.x) * b_vec.y - (b1.y - a1.y) * b_vec.x) / cross;
    if (t < 0 || t > 1) {
        return nullopt;
    }
    Frac u = ((b1.x - a1.x) * a_vec.y - (b1.y - a1.y) * a_vec.x) / cross;
    if (u < 0 || u > 1) {
        return nullopt;
    }
    return pff{a1.x + t * a_vec.x, a1.y + t * a_vec.y};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, m;
    cin >> n >> m;

    vector<pff> a_pts(n), b_pts(m);
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;
        a_pts[i] = pff{Frac(x), Frac(y)};
    }
    for (int i = 0; i < m; i++) {
        ll x, y;
        cin >> x >> y;
        b_pts[i] = pff{Frac(x), Frac(y)};
    }

    vector<pff> int_pts;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a_pts[i] == b_pts[j]) {
                int_pts.push_back(a_pts[i]);
            }
        }
    }

    // a_ptr included in b
    for (int i = 0; i < n; i++) {
        if (find(int_pts.begin(), int_pts.end(), a_pts[i]) != int_pts.end()) {
            continue;
        }
        pff a1 = {a_pts[i].x - Frac(1, 1e9), a_pts[i].y};
        pff a2 = {a1.x, Frac(1e6)};
        int int_cnt = 0;
        for (int j = 0; j < m; j++) {
            pff b1 = b_pts[j];
            pff b2 = b_pts[(j + 1) % m];
            auto intersection = line_intersection(a1, a2, b1, b2);
            if (intersection.has_value()) {
                int_cnt++;
            }
        }
        if (int_cnt == 1) {
            int_pts.push_back(a_pts[i]);
        }
    }

    // b_ptr included in a
    for (int i = 0; i < m; i++) {
        if (find(int_pts.begin(), int_pts.end(), b_pts[i]) != int_pts.end()) {
            continue;
        }
        pff b1 = {b_pts[i].x - Frac(1, 1e9), b_pts[i].y};
        pff b2 = {b1.x, Frac(1e6)};
        int int_cnt = 0;
        for (int j = 0; j < n; j++) {
            pff a1 = a_pts[j];
            pff a2 = a_pts[(j + 1) % n];
            auto intersection = line_intersection(b1, b2, a1, a2);
            if (intersection.has_value()) {
                int_cnt++;
            }
        }
        if (int_cnt == 1) {
            int_pts.push_back(b_pts[i]);
        }
    }

    // a edge intersect b edge
    for (int i = 0; i < n; i++) {
        pff a1 = a_pts[i];
        pff a2 = a_pts[(i + 1) % n];
        for (int j = 0; j < m; j++) {
            pff b1 = b_pts[j];
            pff b2 = b_pts[(j + 1) % m];
            auto intersection = line_intersection(a1, a2, b1, b2);
            if (intersection.has_value()) {
                int_pts.push_back(intersection.value());
            }
        }
    }

    sort(int_pts.begin(), int_pts.end());
    int_pts.erase(unique(int_pts.begin(), int_pts.end()), int_pts.end());

    if (int_pts.size() < 3) {
        cout << "0.0\n";
        return 0;
    }
    sort(int_pts.begin() + 1, int_pts.end(), [&](pff a, pff b) {
        int res = ccw(int_pts[0], a, b);
        if (res == 0) {
            return a < b;
        }
        return res > 0;
    });

    vector<pff> hull;
    hull.push_back(int_pts[0]);
    hull.push_back(int_pts[1]);
    for (int i = 2; i < int_pts.size(); i++) {
        while (hull.size() >= 2) {
            pff p1 = hull[hull.size() - 2];
            pff p2 = hull[hull.size() - 1];
            pff p3 = int_pts[i];
            if (ccw(p1, p2, p3) < 0) {
                hull.pop_back();
            } else {
                break;
            }
        }
        hull.push_back(int_pts[i]);
    }

    // remove collinear points
    vector<pff> final_hull;
    for (int i = 0; i < hull.size(); i++) {
        while (hull.size() >= 2) {
            pff p1 = final_hull[final_hull.size() - 2];
            pff p2 = final_hull[final_hull.size() - 1];
            pff p3 = hull[i];
            if (ccw(p1, p2, p3) == 0) {
                final_hull.pop_back();
            } else {
                break;
            }
        }
        final_hull.push_back(hull[i]);
    }

    if (final_hull.size() >= 3 && ccw(final_hull[final_hull.size() - 2], final_hull.back(), final_hull[0]) == 0) {
        final_hull.pop_back();
    }

    if (final_hull.size() < 3) {
        cout << "0.0\n";
        return 0;
    }

    ld ans = 0.0;
    for (int i = 0; i < hull.size(); i++) {
        pff p1 = hull[i];
        pff p2 = hull[(i + 1) % hull.size()];
        ans += (p1.x * p2.y - p1.y * p2.x).to_ld();
    }

    cout << fixed << setprecision(18) << abs(ans) / 2.0 << "\n";

    return 0;
}

/*
4 4
0 0
10 0
10 10
0 10
1 1
11 1
11 11
1 11
*/