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

    int h, w;
    cin >> h >> w;
    vector<string> grid(h);
    for (int i = 0; i < h; i++) {
        cin >> grid[i];
    }

    vector<vector<bool>> visited(h, vector<bool>(w, false));

    function<bool(int, int)> dfs = [&](int r, int c) -> bool {
        if (c == w) {
            return true;
        }
        if (visited[r][c]) {
            return false;
        }

        visited[r][c] = true;
        for (int dr : {-1, 0, 1}) {
            int nr = r + dr;
            if (nr < 0 || nr >= h) {
                continue;
            }
            if (grid[nr][c] == 'x') {
                continue;
            }
            if (dfs(nr, c + 1)) {
                return true;
            }
        }

        return false;
    };

    int ans = 0;
    for (int i = 0; i < h; i++) {
        if (dfs(i, 0)) {
            ans++;
        }
    }

    cout << ans;

    return 0;
}