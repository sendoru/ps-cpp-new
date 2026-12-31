#include "message.h"
#include <bits/stdc++.h>
using namespace std;

void send_message(std::vector<bool> M, std::vector<bool> C) {
    vector<vector<bool>> p_t(31, vector<bool>(66));
    vector<int> reliable;
    for (int i = 0; i < 31; i++) {
        if (!C[i]) {
            reliable.push_back(i);
        }
    }
    vector<int> message_start(31);
    for (int i = 0; i < reliable.size(); i++) {
        int dist = (reliable[(i + 1) % reliable.size()] - reliable[i] + 31) % 31;
        p_t[reliable[i]][dist - 1] = 1;
        message_start[reliable[i]] = dist;
    }

    int reliable_idx = 0, p_idx = message_start[reliable[0]];
    M.push_back(1);
    for (bool i : M) {
        p_t[reliable[reliable_idx]][p_idx] = i;
        p_idx++;
        if (p_idx == 66) {
            reliable_idx++;
            p_idx = message_start[reliable[reliable_idx]];
        }
    }

    vector<vector<bool>> p(66, vector<bool>(31));
    for (int i = 0; i < 31; i++) {
        for (int j = 0; j < 66; j++) {
            p[j][i] = p_t[i][j];
        }
    }

    for (auto &elem : p) {
        send_packet(elem);
    }
}

std::vector<bool> receive_message(std::vector<std::vector<bool>> R) {
    vector<vector<bool>> r_t(31, vector<bool>(66));
    for (int i = 0; i < 31; i++) {
        for (int j = 0; j < 66; j++) {
            r_t[i][j] = R[j][i];
        }
    }

    vector<int> dists(31), reliable;
    for (int i = 0; i < 31; i++) {
        dists[i] = find(r_t[i].begin(), r_t[i].end(), 1) - r_t[i].begin() + 1;
    }

    for (int i = 0; i < 31; i++) {
        vector<int> cur = {i};
        bool valid = true;
        while (true) {
            if (dists[cur.back()] > 30) {
                valid = false;
                break;
            }
            int next = (cur.back() + dists[cur.back()]) % 31;
            if (next == i) {
                break;
            } else if (find(cur.begin(), cur.end(), next) != cur.end()) {
                valid = false;
                break;
            }
            cur.push_back(next);
        }
        if (valid && cur.size() == 16) {
            reliable = cur;
            break;
        }
    }

    vector<bool> ans;
    for (auto r : reliable) {
        int dist = dists[r];
        for (int i = dist; i < 66; i++) {
            ans.push_back(r_t[r][i]);
        }
    }
    while (ans.back() == 0) {
        ans.pop_back();
    }
    ans.pop_back();
    return ans;
}