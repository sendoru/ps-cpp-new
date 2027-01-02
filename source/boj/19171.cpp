// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef array<ld, 3> point;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ld dist(point a, point b) {
    return sqrt(pow(a[0] - b[0], 2) + pow(a[1] - b[1], 2) + pow(a[2] - b[2], 2));
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    array<point, 3> p;
    for (int i = 0; i < 3; i++) {
        cin >> p[i][0] >> p[i][1] >> p[i][2];
    }

    point opt = {(p[0][0] + p[1][0] + p[2][0]) / 3, (p[0][1] + p[1][1] + p[2][1]) / 3, (p[0][2] + p[1][2] + p[2][2]) / 3};
    ld ans = dist(opt, p[0]) + dist(opt, p[1]) + dist(opt, p[2]);

    ld step_size = 100000;
    for (int _ = 0; _ < 1000000; _++) {
        point gradient = {0, 0, 0};
        for (int i = 0; i < 3; i++) {
            point p_plus = opt, p_minus = opt;
            p_plus[i] += 1e-4;
            p_minus[i] -= 1e-4;
            gradient[i] = (dist(p_plus, p[0]) + dist(p_plus, p[1]) + dist(p_plus, p[2]) - dist(p_minus, p[0]) - dist(p_minus, p[1]) - dist(p_minus, p[2])) / 2e-4;
        }
        for (int i = 0; i < 3; i++) {
            opt[i] -= step_size * gradient[i];
        }
        ld new_ans = dist(opt, p[0]) + dist(opt, p[1]) + dist(opt, p[2]);
        if (new_ans < ans) {
            ans = new_ans;
        }
        step_size *= 0.9999;
    }

    cout << fixed << setprecision(10) << ans;

    return 0;
}

/*
1000000000 1000000000 1000000000
1000000000 -1000000000 1000000000
1000000000 -1000000000 -1000000000
*/