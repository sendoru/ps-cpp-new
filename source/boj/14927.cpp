// #include "atcoder/all"
#pragma GCC optimize("O3")
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

vector<int> s_bit;

int solve(int n, int pre_mask, int cur_mask, int cur_row) {
    if (cur_row == n) {
        return 0;
    }

    int ans = 9999;
    if (cur_row == 0) {
        // cur_row에서 0 ~ 1023 전부 시도
        for (int i = 0; i < (1 << n); i++) {
            int cur_mask_copy = cur_mask;
            int nxt_mask = s_bit[cur_row + 1];
            for (int j = 0; j < n; j++) {
                if ((i >> j) & 1) {
                    // s_bit_next[cur_row][j] 자기 자신 및 상하좌우 뒤집기
                    cur_mask_copy ^= (1 << j);
                    nxt_mask ^= (1 << j); // 아래
                    if (j > 0) {
                        cur_mask_copy ^= (1 << (j - 1)); // 왼쪽
                    }
                    if (j < n - 1) {
                        cur_mask_copy ^= (1 << (j + 1)); // 오른쪽
                    }
                }
            }

            // 다음 줄로 넘어가기
            int next_ans = solve(n, cur_mask_copy, nxt_mask, cur_row + 1);
            ans = min(ans, next_ans + __builtin_popcount(i));
        }
    }

    else {
        // 이전 줄이 0이 되게 하는 경우만 따지자
        auto s_bit_next = s_bit;
        int prev_popcount = __builtin_popcount(pre_mask);
        int nxt_mask = cur_row < n - 1 ? s_bit[cur_row + 1] : 0;
        for (int j = 0; j < n; j++) {
            if ((pre_mask >> j) & 1) {
                // s_bit_next[cur_row][j] 자기 자신 및 상하좌우 뒤집기
                cur_mask ^= (1 << j); // 자기 자신
                // 위는 이미 pre_mask에서 처리됨
                if (cur_row < n - 1) {
                    nxt_mask ^= (1 << j); // 아래
                }
                if (j > 0) {
                    cur_mask ^= (1 << (j - 1)); // 왼쪽
                }
                if (j < n - 1) {
                    cur_mask ^= (1 << (j + 1)); // 오른쪽
                }
            }
        }

        // 현재 줄이 마지막 줄이고 1이 남은 경우는 불가능
        if (cur_row == n - 1) {
            if (cur_mask != 0) {
                return 9999;
            }
        }

        // 다음 줄로 넘어가기
        int next_ans = solve(n, cur_mask, nxt_mask, cur_row + 1);
        ans = next_ans + prev_popcount;
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    s_bit.resize(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int bit;
            cin >> bit;
            s_bit[i] |= (bit << j);
        }
    }

    int ans = solve(n, 0, s_bit[0], 0);
    if (ans >= 9999) {
        cout << -1 << '\n';
    } else {
        cout << ans << '\n';
    }

    return 0;
}