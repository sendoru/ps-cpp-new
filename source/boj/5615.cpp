// #include "atcoder/all"
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ll modpow(ll b, ll e, ll m) {
    ll res = 1;
    while (e > 0) {
        if (e & 1)
            res = ((__int128_t)res * b) % m;
        b = ((__int128_t)b * b) % m;
        e >>= 1;
    }
    return res;
}

bool prime_table[1000001];
void sieve(int n) {
    fill(prime_table, prime_table + n + 1, true);
    prime_table[0] = prime_table[1] = false;
    for (int i = 2; i * i <= n; i++) {
        if (prime_table[i]) {
            for (int j = i * i; j <= n; j += i) {
                prime_table[j] = false;
            }
        }
    }
}

bool miller_rabin(ll n) {
    if (n < 2)
        return false;
    if (n == 2 || n == 3)
        return true;
    if (n % 2 == 0)
        return false;

    ll d = n - 1;
    int r = 0;
    while (d % 2 == 0) {
        d /= 2;
        r++;
    }

    vector<ll> bases = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
    for (ll b : bases) {
        if (b >= n)
            break;

        ll x = modpow(b, d, n);
        if (x == 1 || x == n - 1)
            continue;

        bool composite = true;
        for (int i = 0; i < r - 1; i++) {
            x = ((__int128_t)x * x) % n;
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite)
            return false;
    }
    return true;
}

bool is_prime(ll n) {
    if (n < 1000001) {
        return prime_table[n];
    }
    return miller_rabin(n);
}

vector<ll> factors;
random_device rd;
mt19937_64 gen(rd());
uniform_int_distribution<ll> dis(1, LLONG_MAX);

void pollard_rho(ll n) {
    if (n == 1) {
        return;
    }
    if (is_prime(n)) {
        factors.push_back(n);
        return;
    }

    if (n < 1000001) {
        for (ll i = 2; i * i <= n; i++) {
            while (n % i == 0) {
                factors.push_back(i);
                n /= i;
            }
        }
        if (n > 1) {
            factors.push_back(n);
        }
        return;
    }

    auto f = [n](ll x) { return ((__int128_t)x * x + 1) % n; };
    ll x = dis(gen) % (n - 1) + 1;
    ll y = x, d = 1;
    while (d == 1) {
        x = f(x);
        y = f(f(y));
        d = gcd(abs(x - y), n);

        if (d == n) {
            x = dis(gen) % (n - 1) + 1;
            y = x;
            d = 1;
        }
    }

    pollard_rho(d);
    pollard_rho(n / d);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    sieve(1000000);

    ll n;
    cin >> n;
    int ans = 0;
    while (n--) {
        ll x;
        cin >> x;
        x = 2 * x + 1;
        if (is_prime(x)) {
            ans++;
        }
    }

    cout << ans;
    return 0;
}