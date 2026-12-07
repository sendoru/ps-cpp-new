// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;
typedef complex<double> cpx;

const int OFFSET = 33333;

void fft(vector<cpx> &a, bool inv) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            swap(a[i], a[j]);
        }
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * M_PI / len * (inv ? -1 : 1);
        cpx wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cpx w(1);
            for (int j = 0; j < len / 2; j++) {
                cpx u = a[i + j];
                cpx v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    if (inv) {
        for (cpx &x : a) {
            x /= n;
        }
    }
}

vector<int> convolve(const vector<int> &a, const vector<int> &b) {
    vector<cpx> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < a.size() + b.size()) {
        n <<= 1;
    }
    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++) {
        fa[i] *= fb[i];
    }
    fft(fa, true);

    vector<int> res(n);
    for (int i = 0; i < n; i++) {
        res[i] = round(fa[i].real());
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m, k;
    cin >> n;
    vector<int> a(2 * OFFSET + 1);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        a[x + OFFSET]++;
    }
    cin >> m;
    vector<int> b;
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        b.push_back(x + OFFSET);
    }

    cin >> k;
    vector<int> c(2 * OFFSET + 1);
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        c[x + OFFSET]++;
    }

    auto ac = convolve(a, c);
    ll ans = 0;
    for (auto x : b) {
        ans += ac[2 * x];
    }

    cout << ans << "\n";

    return 0;
}