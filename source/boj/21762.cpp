// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

array<int, 26> get_range_count(const vector<array<int, 26>> &count, int l, int r) {
    if (l > r) {
        return array<int, 26>();
    }
    if (l == 0) {
        return count[r];
    }
    array<int, 26> ret;
    for (int i = 0; i < 26; i++) {
        ret[i] = count[r][i] - count[l - 1][i];
    }
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        string x, y, w;
        cin >> x >> y >> w;
        int xs = x.size(), ys = y.size(), ws = w.size();
        int x_idx = 0, y_idx = 0;
        vector<int> x_match(ws, -1), y_match(ws, -1);
        vector<int> x_match_rev(ws, -1), y_match_rev(ws, -1);

        for (int i = 0; i < ws; i++) {
            // it is guranteed that w[i] is subarray of x and y
            // so we don't need boundary check
            while (x[x_idx] != w[i]) {
                x_idx++;
            }
            while (y[y_idx] != w[i]) {
                y_idx++;
            }
            x_match[i] = x_idx;
            y_match[i] = y_idx;
            x_idx++;
            y_idx++;
        }

        x_idx = xs - 1;
        y_idx = ys - 1;
        for (int i = ws - 1; i >= 0; i--) {
            while (x[x_idx] != w[i]) {
                x_idx--;
            }
            while (y[y_idx] != w[i]) {
                y_idx--;
            }
            x_match_rev[i] = x_idx;
            y_match_rev[i] = y_idx;
            x_idx--;
            y_idx--;
        }

        vector<array<int, 26>> x_count(xs), y_count(ys);
        for (int i = 0; i < xs; i++) {
            if (i > 0) {
                x_count[i] = x_count[i - 1];
            }
            x_count[i][x[i] - 'a']++;
        }
        for (int i = 0; i < ys; i++) {
            if (i > 0) {
                y_count[i] = y_count[i - 1];
            }
            y_count[i][y[i] - 'a']++;
        }

        bool ok = false;
        for (int i = 0; i <= ws; i++) {
            int x_l = (i == 0 ? 0 : x_match[i - 1] + 1);
            int x_r = (i == ws ? xs - 1 : x_match_rev[i] - 1);
            int y_l = (i == 0 ? 0 : y_match[i - 1] + 1);
            int y_r = (i == ws ? ys - 1 : y_match_rev[i] - 1);
            auto x_range_count = get_range_count(x_count, x_l, x_r);
            auto y_range_count = get_range_count(y_count, y_l, y_r);
            for (int j = 0; j < 26; j++) {
                if (x_range_count[j] > 0 && y_range_count[j] > 0) {
                    ok = true;
                    break;
                }
            }
            if (ok) {
                break;
            }
        }

        cout << (ok ? 1 : 0) << "\n";
    }

    return 0;
}