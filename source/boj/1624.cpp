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

    int n;
    cin >> n;

    vector<int> first(2222, -1), last(2222, -1);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        x += 1000;
        if (first[x] == -1) {
            first[x] = i;
        }
        last[x] = i;
    }

    int ans = 1;
    bool down = true;
    int idx = n;
    for (int i = 0; i < 2222; i++) {
        if (first[i] == -1) {
            continue;
        }

        if (down) {
            if (idx > last[i]) {
                idx = first[i];
            } else {
                idx = last[i];
                down = false;
            }
        } else {
            if (idx < first[i]) {
                idx = last[i];
            } else {
                idx = first[i];
                down = true;
                ans++;
            }
        }
    }

    cout << ans;

    return 0;
}