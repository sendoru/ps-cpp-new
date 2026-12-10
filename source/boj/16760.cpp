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

typedef pair<Frac, Frac> pff;

Frac abs(const Frac &f) {
    return Frac(abs(f.num), abs(f.den));
}

int ccw(pff a, pff b, pff c) {
    Frac res = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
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

    int n;
    cin >> n;
    vector<pff> pts(n + 2);
    pts[0] = {Frac(0), Frac(0)};
    pts[n + 1] = {Frac(n + 1), Frac(0)};
    for (int i = 1; i <= n; i++) {
        ll y;
        cin >> y;
        pts[i] = {Frac(i), Frac(y)};
    }

    sort(pts.begin(), pts.end());
    sort(pts.begin() + 1, pts.end(), [&](pff a, pff b) {
        int res = ccw(pts[0], a, b);
        if (res == 0) {
            return a < b;
        }
        return res > 0;
    });

    vector<pff> hull;
    for (int i = 0; i < pts.size(); i++) {
        while (hull.size() >= 2) {
            pff p1 = hull[hull.size() - 2];
            pff p2 = hull[hull.size() - 1];
            pff p3 = pts[i];
            int res = ccw(p1, p2, p3);
            if (res < 0) {
                hull.pop_back();
            } else {
                break;
            }
        }
        hull.push_back(pts[i]);
    }

    vector<Frac> ans(n + 2, Frac(-1));
    ans[0] = ans[n + 1] = Frac(0);
    for (auto [x, y] : hull) {
        if (y != Frac(0)) {
            ans[x.num] = y;
        }
    }

    int pre = 0, nxt = 1;
    while (ans[nxt] == Frac(-1)) {
        nxt++;
    }
    for (int i = 1; i <= n; i++) {
        if (ans[i] == Frac(-1)) {
            ans[i] = ans[pre] + (ans[nxt] - ans[pre]) * Frac(i - pre) / Frac(nxt - pre);
        } else {
            pre = i;
            nxt = i + 1;
            while (ans[nxt] == Frac(-1)) {
                nxt++;
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << (ll)(ans[i].num * 100'000 / ans[i].den) << "\n";
    }

    return 0;
}