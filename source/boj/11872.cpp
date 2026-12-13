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
    // vector<int> grundy(1e3);
    // grundy[1] = 1;
    // for (int i = 2; i < grundy.size(); i++) {
    //     set<int> s;
    //     for (int j = 0; j < i; j++) {
    //         s.insert(grundy[j]);
    //     }
    //     for (int j = 1; j <= i / 2; j++) {
    //         s.insert(grundy[j] ^ grundy[i - j]);
    //     }

    //     while (s.count(grundy[i])) {
    //         grundy[i]++;
    //     }
    // }

    // for (int i = 0; i < 100; i++) {
    //     cout << i << " : " << grundy[i] << "\n";
    // }

    int grundy_sum = 0;
    vector<int> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        if (p[i] % 4 == 0) {
            p[i]--;
        } else if (p[i] % 4 == 3) {
            p[i]++;
        }
        grundy_sum ^= p[i];
    }

    cout << (grundy_sum ? "koosaga" : "cubelover");

    return 0;
}