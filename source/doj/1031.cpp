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

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        n--;
        int a, b;
        cin >> a >> b;
        if (b < n) {
            cout << "NO\n";
        } else if (b == n) {
            if (a == 1) {
                cout << "YES\n";
                for (int i = 0; i < n; i++) {
                    cout << "1 ";
                }
                cout << "\n";
            } else {
                cout << "NO\n";
            }
        } else {
            vector<int> res(n);
            int parity_diff = (b - a) % 2;
            bool ok = true;
            if (parity_diff == 1) {
                res[0] = 1;
                b--;
            }
            for (int i = parity_diff; i < n; i += 2) {
                res[i] = 1;
                a--;
                b--;
                if (a == 0) {
                    for (int j = i + 1; j < n - 1; j += 2) {
                        res[j] = res[j + 1] = 1;
                        b -= 2;
                    }
                    break;
                }
            }

            if (a != 0) {
                ok = false;
            }

            if (!ok) {
                cout << "NO\n";
                continue;
            }

            for (int i = 0; i < n; i++) {
                if (res[i] == 0) {
                    if (b == 0) {
                        ok = false;
                        break;
                    }
                    res[i] = 2;
                    b -= 2;
                }
            }

            if (!ok) {
                cout << "NO\n";
                continue;
            }

            res[0] += b;
            cout << "YES\n";
            for (int i = 0; i < n; i++) {
                cout << res[i] << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}