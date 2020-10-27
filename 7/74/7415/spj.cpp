#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace std;

inline void judge_exit(double score) {
    printf("%.2lf\n", score);
    exit(0);
}

namespace Reader {
    const int BUFFER_SIZE = 1 << 20;
    char rb[BUFFER_SIZE], *rp = rb, *rt = rb, reof = 0;
    FILE *fin;
    inline char read_char() {
        if (rp == rt) {
            if (reof) {
                return -1;
            }
            rt = rb + fread(rb, 1, BUFFER_SIZE, fin);
            if (reof |= (rt == rb)) {
                return -1;
            }
            rp = rb;
        }
        return *rp ++;
    }
    inline void readcheck_space() {
        char ch = read_char();
        if (ch != ' ') {
            fprintf(stderr, "格式错误，期望空格\n");
            judge_exit(0);
        }
    }
    inline void readcheck_endl() {
        char ch = read_char();
        for (; ch == ' '; ch = read_char());
        if (ch != '\n' && (ch != '\r' || (ch = read_char()) != '\n')) {
            fprintf(stderr, "格式错误，期望换行\n");
            judge_exit(0);
        }
    }
    inline void readcheck_eof() {
        char ch = read_char();
        if (ch != -1) {
            fprintf(stderr, "格式错误，期望文件末尾\n");
            judge_exit(0);
        }
    }
    inline int readcheck_int() {
        int x = 0;
        char ch = read_char(), flag = 0;
        if (ch != '-' && (ch < '0' || ch > '9')) {
            fprintf(stderr, "格式错误，期望数字\n");
            judge_exit(0);
        }
        if (ch == '-') {
            flag = 1;
            ch = read_char();
            if (ch < '0' || ch > '9') {
                fprintf(stderr, "格式错误，期望数字\n");
                judge_exit(0);
            }
        }
        for (; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        rp --;
        return flag ? -x : x;
    }
}

const int MAX_N = 4000 + 5;
const int MAX_M = 1000000 + 5;

int N, M;
vector<int> line[MAX_N];
vector<int> ver[MAX_M];
int vis[MAX_N];
char ok[MAX_N][MAX_N];

int main() {
    FILE *fi = fopen("INPUT.TXT", "r");
    fscanf(fi, "%d", &N);
    int ansM = (N - 1) / 6 * 5 + 1 + (N - 1) % 6 - (N % 6 != 2) - (N == 6);
    fclose(fi);

    Reader::fin = fopen("OUTPUT.TXT", "r");
    M = Reader::readcheck_int();
    if (M < 0 || M >= ansM + 15) {
        fprintf(stderr, "M=%d 错误\n", M);
        judge_exit(0);
    }
    Reader::readcheck_endl();
    for (int i = 1; i <= N; i ++) {
        int c = Reader::readcheck_int();
        Reader::readcheck_space();
        if (c < 2 || c > M) {
            fprintf(stderr, "第 %d 条线路 c=%d 错误\n", i, c);
            judge_exit(0);
        }
        for (int j = 1; j <= c; j ++) {
            int x = Reader::readcheck_int();
            if (j < c) {
                Reader::readcheck_space();
            } else {
                Reader::readcheck_endl();
            }
            if (x < 1 || x > M || vis[x] == i) {
                fprintf(stderr, "第 %d 条线路第 %d 个车站 =%d 错误\n", i, j, x);
                judge_exit(0);
            }
            vis[x] = i;
            line[i].push_back(x);
            ver[x].push_back(i);
            if (ver[x].size() > 3) {
                fprintf(stderr, "第 %d 条线路时，第 %d 个车站被超过3条线路经过 错误\n", i, x);
                judge_exit(0);
            }
        }
    }
    Reader::readcheck_eof();
    for (int i = 1; i <= N; i ++) {
        for (int j1 = 0; j1 < (int) line[i].size(); j1 ++) {
            const vector<int> &v1 = ver[line[i][j1]];
            for (int j2 = j1 + 1; j2 < (int) line[i].size(); j2 ++) {
                const vector<int> &v2 = ver[line[i][j2]];
                for (register int l1: v1) {
                    for (register int l2: v2) {
                        ok[l1][l2] = 1;
                    }
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (!ok[i][j] && !ok[j][i]) {
                fprintf(stderr, "第 %d,%d 两条线路没有关联 错误\n", i, j);
                judge_exit(0);
            }
        }
    }
    fprintf(stderr, "正确 ansM=%d, M=%d, 得分 %d\n", ansM, M, max(0, min(10, ansM + 15 - M)));
    judge_exit(0.1 * max(0, min(10, ansM + 15 - M)));
    return 0;
}