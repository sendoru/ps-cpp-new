// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

int floor_log2(int x) {
    assert(x > 0);
    int res = 0;
    while (x > 1) {
        x >>= 1;
        res++;
    }
    return res;
}

map<pii, int> dp;

int solve(int l, int r) {
    if (dp.find({l, r}) != dp.end()) {
        return dp[{l, r}];
    }
    if (l == 0 && r == 0) {
        return 0;
    }
    auto &res = dp[{l, r}];
    // if (l == 0) {
    //     int nl = 0;
    //     int add = 1;
    //     int move = 0;
    //     while (nl + add <= r) {
    //         nl += add;
    //         add *= 2;
    //         move++;
    //         dp[{l, r}] = max(dp[{l, r}], move + solve(0, r - nl));
    //     }
    //     return dp[{l, r}];
    // }
    int mid = 0;
    int add = 1;
    int move = 0;
    while (mid + add <= r) {
        mid += add;
        add *= 2;
        move++;
    }
    if (mid <= l) {
        return dp[{l, r}] = move + solve(l - mid, r - mid);
    }
    int pre_res_1;
    if (l <= mid - add / 2) {
        pre_res_1 = move - 1 + solve(0, add / 2 - 1);
    } else {
        pre_res_1 = move - 1 + solve(l - (mid - add / 2), add / 2 - 1);
    }
    int pre_res_2 = move + solve(0, r - mid);
    return dp[{l, r}] = max(pre_res_1, pre_res_2);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<int> test(1000);
    test[1] = 1;
    for (int i = 2; i < 1000; i++) {
        int j = floor_log2(i + 1) - 1;
        test[i] = test[i - (1 << (j + 1)) + 1] + j + 1;
        // cout << i << ": " << test[i] << "\n";
        // if (test[i] < test[i - 1]) {
        //     cout << "Inversion at " << i << "\n";
        // }
    }

    // for (int i = 1; i < 1000; i++) {
    //     for (int j = i; j < 1000; j++) {
    //         if (solve(i, j) != *max_element(test.begin() + i, test.begin() + j + 1)) {
    //             cout << "Erorr at " << i << ", " << j + 1 << "\n";
    //         }
    //     }
    // }

    int t;
    cin >> t;

    while (t--) {
        int l, r;
        cin >> l >> r;
        cout << solve(l, r) << "\n";
    }

    return 0;
}