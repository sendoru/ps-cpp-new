// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

struct Trie {
    int node_cnt;
    vector<vector<int>> child;
    vector<bool> terminal;

    Trie() {
        node_cnt = 1;
        child.assign(1, vector<int>(128, -1));
        terminal.assign(1, false);
    }

    void insert(const string &s) {
        int cur = 0;
        for (char c : s) {
            if (child[cur][c] == -1) {
                child[cur][c] = node_cnt++;
                child.emplace_back(128, -1);
                terminal.push_back(false);
            }
            cur = child[cur][c];
        }
        terminal[cur] = true;
    }

    int max_prefix_match(const string &s) {
        int cur = 0;
        int res = 0;
        for (char c : s) {
            if (child[cur][c] == -1) {
                break;
            }
            cur = child[cur][c];
            res++;
        }
        return res;
    }

    bool has_prefix(const string &s) {
        int cur = 0;
        for (char c : s) {
            if (child[cur][c] == -1) {
                return false;
            }
            cur = child[cur][c];
        }
        return true;
    }

    bool has_string(const string &s) {
        int cur = 0;
        for (char c : s) {
            if (child[cur][c] == -1) {
                return false;
            }
            cur = child[cur][c];
        }
        return terminal[cur];
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n1;
        cin >> n1;
        vector<string> s1(n1);
        for (auto &s : s1) {
            cin >> s;
        }
        int n2;
        cin >> n2;
        vector<string> s2(n2);
        for (auto &s : s2) {
            cin >> s;
        }

        Trie trie_s2;
        for (auto &s : s2) {
            trie_s2.insert(s);
        }

        if (n2 == 0) {
            cout << 1 << "\n";
            continue;
        }

        Trie trie_s1;
        int ans = 0;
        for (auto &s : s1) {
            string to_push;
            int max_match = trie_s2.max_prefix_match(s);
            if (max_match == s.size()) {
                to_push = s;
            } else {
                to_push = s.substr(0, max_match + 1) + "*";
            }
            if (!trie_s1.has_string(to_push)) {
                ans++;
                trie_s1.insert(to_push);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}