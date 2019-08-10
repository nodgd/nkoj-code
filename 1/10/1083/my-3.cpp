#include <cstdio>
#include <algorithm>
#include <string>
#include <vector>
#include <queue>
#include <map>

using namespace std;

typedef unsigned long long u64;

const int MAX_N = 200 + 5;

int n, N;
u64 coding_f[MAX_N][MAX_N][3];

void init_hash() {
    coding_f[0][0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= n && j <= i; j ++) {
            for (int k = 0; k <= 2; k ++) {
                if (i - j - k > n) {
                    continue;
                }
                u64 t = 0;
                t += j >= 1 ? coding_f[i - 1][j - 1][k] : 0;
                t += k >= 1 ? coding_f[i - 1][j][k - 1] : 0;
                t += i - j - k >= 1 ? coding_f[i - 1][j][k] : 0;
                coding_f[i][j][k] = t;
            }
        }
    }
}

u64 coding(const string &s) {
    int c0 = 2, c1 = n;
    u64 res = 0;
    for (int i = 0; i < N; i ++) {
        if (s[i] == '_') {
            c0 --;
        } else if (s[i] == 'O') {
            res += c0 > 0 ? coding_f[N - i - 1][c1][c0 - 1] : 0;
            c1 --;
        } else {
            res += c0 > 0 ? coding_f[N - i - 1][c1][c0 - 1] : 0;
            res += c1 > 0 ? coding_f[N - i - 1][c1 - 1][c0] : 0;
        }
    }
    return res + 1;
}

string decoding(u64 k) {
    k --;
    string s(N, '*');
    int c0 = 2, c1 = n;
    for (int i = 0; i < N; i ++) {
        if (c0 >= 1) {
            if (k < coding_f[N - i - 1][c1][c0 - 1]) {
                s[i] = '_';
                c0 --;
                continue;
            } else {
                k -= coding_f[N - i - 1][c1][c0 - 1];
            }
        }
        if (c1 >= 1) {
            if (k < coding_f[N - i - 1][c1 - 1][c0]) {
                s[i] = 'O';
                c1 --;
                continue;
            } else {
                k -= coding_f[N - i - 1][c1 - 1][c0];
            }
        }
    }
    return s;
}

int get_priority(const string &s, const string &sample) {
    int res = 0;
    for (int i = 0; i < N; i ++) {
        res += s[i] != sample[i];
    }
    return res >= 4 ? (res - 1) >> 1 : res >= 1 ? 2 : 0;
}

void abfs(const string &st, const string &en) {
    priority_queue<pair<int, u64>> que;
    map<u64, pair<int, u64>> dis;
    bool ans_flag = false;
    u64 st_code = coding(st);

    if (1) {
        u64 en_code = coding(en);
        int en_prio = get_priority(en, st);
        que.push(make_pair(en_prio, en_code));
        dis[en_code] = make_pair(0, 0ull);
    }

    while (!que.empty()) {
        u64 p_code = que.top().second;
        que.pop();
        string p = decoding(p_code);
        int p_pos = p.find('_');
        int p_dis = dis[p_code].first;

        for (int i = 0; i < N - 1; i ++) {
            if (i - p_pos >= -2 && i - p_pos <= 2) {
                continue;
            }
            string q = p;
            swap(q[i], q[p_pos]);
            swap(q[i + 1], q[p_pos + 1]);

            u64 q_code = coding(q);
            int q_dis = p_dis + 1;
            if (q_code == st_code) {
                dis[q_code] = make_pair(q_dis, p_code);
                ans_flag = true;
                break;
            }
            if (dis.find(q_code) == dis.end()) {
                dis[q_code] = make_pair(q_dis, p_code);
                int q_prio = get_priority(q, st) + q_dis;
                if (q_prio <= n + 1) {
                    que.push(make_pair(q_prio, q_code));
                }
            }
        }
        if (ans_flag) {
            break;
        }
    }
    if (ans_flag) {
        int step = 0;
        for (u64 p = st_code; p; p = dis[p].second) {
            string p_str = decoding(p);
            printf("step %d:%s\n", step, p_str.c_str());
            step ++;
        }
    } else {
        printf("error: ans_flag == false\n");
    }
}


int main() {
    scanf("%d", &n);
    N = n * 2 + 2;
    string st(N, '_'), en(N, '_');
    for (int i = 0; i < n; i ++) {
        st[i] = 'O';
        st[i + n] = '*';
        en[2 + i * 2] = 'O';
        en[3 + i * 2] = '*';
    }
    init_hash();
    abfs(st, en);
    return 0;
}