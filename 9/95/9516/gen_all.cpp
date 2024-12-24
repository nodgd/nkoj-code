#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9516);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

int N;

string dfs(int c, int p, string e = "") {
    assert(p >= 1);
    string res;
    if (c < 26 && (c == 0 || Rand() % p == 0)) {
        res.resize(1, 'a' + c);
    } else {
        res += dfs(c - 1, p - (Rand() % 3 == 0));
        res += dfs(c - 1, p - (Rand() % 3 == 0));
    }
    int la = -1;
    for (; c == 26 && res.size() < N && p > 1 && Rand() % p; p --) {
        string tmp = dfs(26, Rand() % 3 + 2, e + "--");
        stack<char> st;
        vector<int> pos;
        pos.push_back(0);
        for (int i = 0; i < (int)res.size(); i ++) {
            if (st.empty() || st.top() != res[i]) {
                st.push(res[i]);
            } else {
                st.pop();
            }
            if (st.empty() || st.top() != tmp.front()) {
               pos.push_back(i + 1);
            }
        }
        int x = pos[Rand() % (int)(pos.size())];
        int j = lower_bound(pos.begin(), pos.end(), la) - pos.begin();
        if (j < pos.size() && pos[j] == la) x = la;
        la = x;
        res = res.substr(0, x) + tmp + res.substr(x);
    }
    return res;
}

void gen_one(int N, int Q) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fout = fopen(fn, "w");

    printf("[fn=%s]\n", fn);
    string s;
    ::N = N;
    
    while (s.size() < N) {
        string t;
        do {
            vector<string> vt;
            int len = 1e9;
            for (; vt.empty() || Rand() % 5; ) {
                vt.push_back(dfs(26, 5));
                len = min(len, (int)vt.back().size());
            }
            for (int i = 0; i < vt.size(); i ++) {
                if (vt[i].size() == len) {
                    t = vt[i];
                    break;
                }
            }
        } while (t.size() > N);
        printf(" t=(%d)%s\n", (int)t.size(), t.c_str());
        fflush(stdout);
        s += t;
    }
    s.resize(N);

    static int f[MAX_N][30], g[MAX_N][22], gs[MAX_N];
    long long GS = 0;
    for (int i = N; i >= 1; i --) {
        int c = s[i - 1] - 'a';
        f[i][c] = i + 1;
        for (int j = c; j < 26 && f[i][c]; j ++) {
            f[i][j + 1] = f[f[i][j]][j];
        }
        if (g[i][0] = f[i][26]) {
            gs[i] = gs[g[i][0]] + 1;
            GS += gs[i];
            for (int j = 0; j < 20 && g[i][j]; j ++) {
                g[i][j + 1] = g[g[i][j]][j];
            }
            for (int j = 0; j < 26; j ++) {
                if (!f[i][j]) {
                    f[i][j] = f[g[i][0]][j];
                }
            }
        }
    }
    fprintf(stderr, "GS=%lld\n", GS);

    vector<pair<int,int>> qr;
    if (GS > 1e7) exit(0);
    for (int i = 1; i <= N; i ++) {
        for (int j = g[i][0]; j; j = g[j][0]) {
            qr.push_back(make_pair(i, j - 1));
        }
    }
    set<pair<int,int>> qs;
    for (auto t: qr) qs.insert(t);
    for (; qr.size() < Q; ) {
        int l, r;
        while (1) {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            auto t = make_pair(l, r);
            if (!qs.count(t)) {
                qs.insert(t);
                qr.push_back(t);
                break;
            }
        }
    }
    shuffle(qr.begin(), qr.end(), Rand);


    fprintf(fout, "%s\n", s.c_str());
    fprintf(fout, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        l = qr[i - 1].first;
        r = qr[i - 1].second;
        fprintf(fout, "%d %d\n", l, r);
    }
    fclose(fout);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100, 100);
    gen_one(1000, 1000);
    gen_one(10000, 10000);
    gen_one(100000, 100000);
    gen_one(500000, 1000000);
    return 0;
}