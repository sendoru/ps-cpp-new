// 그동안 이룬 결실도, 못다 한 각오도 있었다.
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

    ll n, x;
    cin >> n >> x;
    x *= 2;
    vector<ll> c(n);
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        c[i] *= 2;
    }

    multiset<ll> s;
    for (auto elem : c) {
        s.insert(elem);
    }

    ll ans = 0;
    while (!s.empty()) {
        auto it = s.end();
        it--;
        ll cur = *it;
        s.erase(it);
        if (cur >= x) {
            ans++;
            continue;
        }
        if (s.empty()) {
            break;
        }
        ll need = x / 2 - cur;
        auto it2 = s.lower_bound(need);
        if (it2 == s.end()) {
            it2 = s.begin();
            ll val = *it2 + cur + x / 2;
            s.erase(it2);
            s.insert(val);
        } else {
            s.erase(it2);
            ans++;
        }
    }

    cout << ans;

    return 0;
}