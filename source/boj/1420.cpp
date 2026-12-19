// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

#define r first
#define c second

vector<int> dr = {0, 1, -1, 0, 0};
vector<int> dc = {0, 0, 0, 1, -1};

map<pii, int> get_dir = {
    {{0, 0}, 0},
    {{1, 0}, 1},
    {{-1, 0}, 2},
    {{0, 1}, 3},
    {{0, -1}, 4},
};

vector<int> pdir_to_dir = {0, 2, 1, 4, 3};

struct Node {
    int r, c;
    bool is_out;

    bool operator<(const Node &other) const {
        if (r != other.r) {
            return r < other.r;
        }
        if (c != other.c) {
            return c < other.c;
        }
        return is_out < other.is_out;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int h, w;
    cin >> h >> w;
    vector<string> grid(h);
    Node source, sink;
    for (int i = 0; i < h; i++) {
        cin >> grid[i];
        for (int j = 0; j < w; j++) {
            if (grid[i][j] == 'K') {
                source = {i, j, true};
            } else if (grid[i][j] == 'H') {
                sink = {i, j, false};
            }
        }
    }

    if (abs(source.r - sink.r) + abs(source.c - sink.c) == 1) {
        cout << -1;
        return 0;
    }

    // (r, c, is_out, dir)
    // dir -1 means in -> out in same cell
    map<pair<Node, int>, int> cap;

    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            if (grid[r][c] == '#') {
                continue;
            }
            for (int dir = 1; dir <= 4; dir++) {
                int nr = r + dr[dir];
                int nc = c + dc[dir];
                if (nr < 0 || nr >= h || nc < 0 || nc >= w) {
                    continue;
                }
                if (grid[nr][nc] == '#') {
                    continue;
                }
                cap[{Node(r, c, true), dir}] = 1;
            }

            cap[{Node(r, c, false), 0}] = 1;
        }
    }

    int ans = 0;
    while (true) {
        bool found = false;
        map<Node, Node> prev;
        queue<Node> q;
        q.push({source.r, source.c, true});
        while (!q.empty()) {
            auto [r, c, is_out] = q.front();
            q.pop();

            if (r == sink.r && c == sink.c && !is_out) {
                found = true;
                break;
            }

            for (int dir = 0; dir < 5; dir++) {
                int nr = r + dr[dir];
                int nc = c + dc[dir];
                bool nout = !is_out;
                if (cap[{Node(r, c, is_out), dir}] <= 0) {
                    continue;
                }
                if (nr < 0 || nr >= h || nc < 0 || nc >= w) {
                    continue;
                }
                if (grid[nr][nc] == '#') {
                    continue;
                }
                if (prev.count(Node(nr, nc, nout))) {
                    continue;
                }
                prev[Node(nr, nc, nout)] = {r, c, is_out};
                q.push({nr, nc, nout});
            }
        }

        if (!found) {
            break;
        }

        int amount = 1e9;
        int r = sink.r;
        int c = sink.c;
        bool is_out = false;
        while (!(r == source.r && c == source.c && is_out)) {
            auto [pr, pc, pout] = prev[Node(r, c, is_out)];
            int dir = get_dir[{r - pr, c - pc}];
            amount = min(amount, cap[{Node(pr, pc, pout), dir}]);
            r = pr;
            c = pc;
            is_out = pout;
        }

        r = sink.r;
        c = sink.c;
        is_out = false;
        while (!(r == source.r && c == source.c && is_out)) {
            auto [pr, pc, pout] = prev[Node(r, c, is_out)];
            int dir = get_dir[{r - pr, c - pc}];
            cap[{Node(pr, pc, pout), dir}] -= amount;
            cap[{Node(r, c, is_out), pdir_to_dir[dir]}] += amount;
            r = pr;
            c = pc;
            is_out = pout;
        }

        ans += amount;
    }

    cout << ans;

    return 0;
}