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
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<int> max_l(n), max_r(n);
    max_l[0] = a[0];
    for (int i = 1; i < n; i++) {
        max_l[i] = max(max_l[i - 1], a[i]);
    }
    max_r[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        max_r[i] = max(max_r[i + 1], a[i]);
    }
    vector<int> max_l_sub_edge(n), max_r_sub_edge(n);
    max_l_sub_edge[0] = -1e9;
    for (int i = 1; i < n; i++) {
        max_l_sub_edge[i] = max(max_l_sub_edge[i - 1], a[i]);
    }
    max_r_sub_edge[n - 1] = -1e9;
    for (int i = n - 2; i >= 0; i--) {
        max_r_sub_edge[i] = max(max_r_sub_edge[i + 1], a[i]);
    }

    int ans = 1e9;

    for (int mid = 2; mid <= n - 2; mid++) {
        int left = min(a[0] + max_l_sub_edge[mid - 1], max_l[mid - 2] + a[mid - 1]);
        int right = min(a[n - 1] + max_r_sub_edge[mid], max_r[mid + 1] + a[mid]);
        ans = min(ans, left + right);
    }

    cout << ans;

    return 0;
}