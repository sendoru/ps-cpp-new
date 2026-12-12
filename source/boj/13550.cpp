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

const ll BSIZE = 320;

struct Query {
    int l, r, idx;
    bool operator<(const Query &other) const {
        if (l / BSIZE != other.l / BSIZE) {
            return l / BSIZE < other.l / BSIZE;
        }
        return r < other.r;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, mod;
    cin >> n >> mod;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        a[i] = (a[i] + a[i - 1]) % mod;
    }

    vector<int> unique_a = a;
    sort(unique_a.begin(), unique_a.end());
    unique_a.erase(unique(unique_a.begin(), unique_a.end()), unique_a.end());

    for (int i = 0; i <= n; i++) {
        a[i] = lower_bound(unique_a.begin(), unique_a.end(), a[i]) - unique_a.begin();
    }

    vector<deque<int>> indices(unique_a.size());

    int k;
    cin >> k;

    vector<Query> queries(k);
    for (int i = 0; i < k; i++) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].l--;
        queries[i].idx = i;
    }

    sort(queries.begin(), queries.end());
    vector<int> ans(k);
    vector<int> range_cnt(100'001);
    vector<int> cur_block_sum(100'001 / BSIZE + 10);
    int cl = 0, cr = -1;
    int cur_max = 0;
    for (auto &q : queries) {
        while (cr < q.r) {
            cr++;
            int val = a[cr];
            if (!indices[val].empty()) {
                int diff = indices[val].back() - indices[val].front();
                range_cnt[diff]--;
                cur_block_sum[diff / BSIZE]--;
            }
            indices[val].push_back(cr);
            int diff = indices[val].back() - indices[val].front();
            range_cnt[diff]++;
            cur_block_sum[diff / BSIZE]++;
            if (indices[val].back() - indices[val].front() > cur_max) {
                cur_max = diff;
            }
        }
        while (cr > q.r) {
            int val = a[cr];
            int diff = indices[val].back() - indices[val].front();
            range_cnt[diff]--;
            cur_block_sum[diff / BSIZE]--;
            indices[val].pop_back();
            if (!indices[val].empty()) {
                int diff = indices[val].back() - indices[val].front();
                range_cnt[diff]++;
                cur_block_sum[diff / BSIZE]++;
            }
            cr--;
        }
        while (cl < q.l) {
            int val = a[cl];
            int diff = indices[val].back() - indices[val].front();
            range_cnt[diff]--;
            cur_block_sum[diff / BSIZE]--;
            indices[val].pop_front();
            if (!indices[val].empty()) {
                int diff = indices[val].back() - indices[val].front();
                range_cnt[diff]++;
                cur_block_sum[diff / BSIZE]++;
            }
            cl++;
        }
        while (cl > q.l) {
            cl--;
            int val = a[cl];
            if (!indices[val].empty()) {
                int diff = indices[val].back() - indices[val].front();
                range_cnt[diff]--;
                cur_block_sum[diff / BSIZE]--;
            }
            indices[val].push_front(cl);
            int diff = indices[val].back() - indices[val].front();
            range_cnt[diff]++;
            cur_block_sum[diff / BSIZE]++;
            if (indices[val].back() - indices[val].front() > cur_max) {
                cur_max = diff;
            }
        }
        int cur_block = cur_max / BSIZE;
        while (cur_block >= 0 && cur_block_sum[cur_block] == 0) {
            cur_block--;
        }
        if (cur_block >= 0) {
            cur_max = cur_block * BSIZE + BSIZE - 1;
        } else {
            cur_max = 0;
        }
        while (cur_max > 0 && range_cnt[cur_max] == 0) {
            cur_max--;
        }
        ans[q.idx] = cur_max;
    }

    for (auto &x : ans) {
        cout << x << "\n";
    }

    return 0;
}