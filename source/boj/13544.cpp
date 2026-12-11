// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct MergeSortTree {
    int _n;
    vector<vector<int>> tree;

    MergeSortTree(int n) {
        _n = 1;
        while (_n < n) {
            _n <<= 1;
        }
        tree.resize(2 * _n);
    }

    void build(vector<int> &arr) {
        for (int i = 0; i < arr.size(); i++) {
            tree[i + _n].push_back(arr[i]);
        }
        for (int i = _n - 1; i > 0; i--) {
            merge(tree[2 * i].begin(), tree[2 * i].end(),
                  tree[2 * i + 1].begin(), tree[2 * i + 1].end(),
                  back_inserter(tree[i]));
        }
    }

    int query(int l, int r, int x) {
        l += _n;
        r += _n;
        int res = 0;
        while (l < r) {
            if (l & 1) {
                res += upper_bound(tree[l].begin(), tree[l].end(), x) - tree[l].begin();
                l++;
            }
            if (r & 1) {
                r--;
                res += upper_bound(tree[r].begin(), tree[r].end(), x) - tree[r].begin();
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    MergeSortTree mst(n);
    mst.build(arr);

    int q;
    cin >> q;
    int last_ans = 0;
    while (q--) {
        int a, b, c;
        cin >> a >> b >> c;
        int l = a ^ last_ans;
        int r = b ^ last_ans;
        int x = c ^ last_ans;
        int ans = mst.query(l - 1, r, x);
        cout << (r - l + 1) - ans << "\n";
        last_ans = (r - l + 1) - ans;
    }

    return 0;
}