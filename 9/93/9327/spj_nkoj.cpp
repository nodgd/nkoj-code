#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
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

const int MAX_N = 1000000 + 5;
int N, a[MAX_N], b[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0, "file error");

    N = read_int();
    for (int i = 1; i <= N << 1; i ++) a[i] = read_int();
    for (int i = 1; i <= N << 1; i ++) b[i] = read_int();
    fclose(fin);
    
    if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N << 1) {
        judge_exit(0, "length error");
    }
    for (int i = 0; i < N << 1; i ++) {
        if (buf[i] != 'A' && buf[i] != 'B') {
            judge_exit(0, "neither 'A' nor 'B'");
        }
    }
    for (int i = 1; i <= N << 1; i ++) {
        a[i] = buf[i - 1] == 'A' ? a[i] : b[i];
    }
    for (int i = 2; i <= N << 1; i ++) {
        if (a[i - 1] > a[i]) {
            judge_exit(0, "wrong answer");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}