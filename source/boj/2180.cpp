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
    vector<pll> ab;
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        if (b != 0) {
            ab.push_back({a, b});
        }
    }

    n = ab.size();

    sort(ab.begin(), ab.end(), [](const pll &ab1, const pll &ab2) {
        return ab1.first * ab2.second > ab2.first * ab1.second;
    });

    ll cur_time = 0;
    for (int i = 0; i < n; i++) {
        cur_time += cur_time * ab[i].first + ab[i].second;
        cur_time %= 40000;
    }

    cout << cur_time;

    return 0;
}