const int Answer[105] = {};

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}
inline string read_string() {
    string s;
    char ch = read_char();
    for (; ch <= ' '; ch = read_char());
    for (; ch > ' '; ch = read_char()) {
        s.push_back(ch);
    }
    return s;
}

const int MAX_N = 77777 + 5;
const int MAX_M = 250000 + 5;

int T, N, M, AC;
string name[MAX_N];
struct Message {
    int a, b, c;
} msg[MAX_M];
int p[MAX_M], vis[MAX_N];

int get_id(const string &str) {
    int i = lower_bound(name + 1, name + 1 + N, str) - name;
    return name[i] == str ? i : 0;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    T = read_int(), AC = 1;
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int(), M = read_int();
        for (int i = 1; i <= N; i ++) {
            name[i] = read_string();
        }
        sort(name + 1, name + 1 + N);
        for (int i = 1; i <= M; i ++) {
            msg[i].a = get_id(read_string());
            msg[i].b = get_id(read_string());
            string c = read_string();
            msg[i].c = !msg[i].b ? 0 : c == "loushang" ? 1 : c == "louxia" ? 2 : 0;
        }
        int Ans = Answer[tid - 1], ans = -1;

        if (fscanf(fout, "%d", &ans) != 1) {
            sprintf(buf, "Case %d: read answer failed", tid);
            quitf(0, buf);
        }
        if (ans != Ans) {
            sprintf(buf, "Case %d: wrong answer", tid);
            quitf(0, buf);
        }
        for (int i = 1; i <= M; i ++) {
            if (fscanf(fout, "%d", &p[i]) != 1 || 
                p[i] < 1 || p[i] > M || vis[p[i]] == tid) {
                sprintf(buf, "Case %d: read permutation failed", tid);
                quitf(0, buf);
            }
            vis[p[i]] = tid;
        }

        ans = 0;
        for (int i = 1; i <= M; i ++) {
            ans += msg[p[i]].c == 1 && i < M && msg[p[i]].b == msg[p[i + 1]].a;
            ans += msg[p[i]].c == 2 && i > 1 && msg[p[i]].b == msg[p[i - 1]].a;
        }
        if (ans != Ans) AC = 0;
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    if (!AC) {
        quitf(0.5, "answer correct right but method wrong");
    }
    quitf(1, "all accepted");
    return 0;
}