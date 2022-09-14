int test_cases[][2] = {
{0,0},
{0,129818},
{0,453308},
{0,480187},
{0,714164},
{0,754177},
{0,809654},
{0,898374},
{0,914452},
{-1,-1}
};

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef unsigned long long u64;

const int MAX_V = 26 + 5;
const int MAX_N = 100 + 5;
const int P1 = 998244353;
const int P2 = 1000000007;

int N;
u64 var[MAX_V];
struct Instruction {
    char o, x, y, z;
    u64 vy, vz;
} ins[MAX_N];


bool str_to_u64(const char* s, u64 &v) {
    const u64 INF = ~0ull;
    int len = strlen(s);
    v = 0;
    for (int i = 0; i < len; i ++) {
        if (s[i] < '0' || s[i] > '9') {
            return 0;
        }
        if (v > (INF - (s[i] - '0')) / 10) {
            return 0;
        }
        v = v * 10 + (s[i] - '0');
    }
    return 1;
}
int main() {
    fout = fopen("output.txt", "r");
    if (!fout) {
        judge_exit(0, "file error");
    }
    if (fscanf(fout, "%d", &N) != 1) {
        judge_exit(0, "read n failed");
    }
    if (N < 1 || N > 100) {
        judge_exit(0, "n out of range");
    }

    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != 3 ||
            strcmp(buf, "add") && strcmp(buf, "mul") && strcmp(buf, "rem")) {
            sprintf(buf, "read line %d failed (0)", i);
            judge_exit(0, buf);
        }
        ins[i].o = buf[0];

        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != 1) {
            sprintf(buf, "read line %d failed (1)", i);
            judge_exit(0, buf);
        }
        ins[i].x = buf[0];

        if (fscanf(fout, "%s", buf) != 1) {
            sprintf(buf, "read line %d failed (2)", i);
            judge_exit(0, buf);
        }
        if (strlen(buf) == 1 && 'A' <= buf[0] && buf[0] <= 'Z') {
            ins[i].y = buf[0];
        } else if (!str_to_u64(buf, ins[i].vy)) {
            sprintf(buf, "read line %d failed (3)", i);
            judge_exit(0, buf);
        }

        if (ins[i].o == 'r') continue;

        if (fscanf(fout, "%s", buf) != 1) {
            sprintf(buf, "read line %d failed (4)", i);
            judge_exit(0, buf);
        }
        if (strlen(buf) == 1 && 'A' <= buf[0] && buf[0] <= 'Z') {
            ins[i].z = buf[0];
        } else if (!str_to_u64(buf, ins[i].vz)) {
            sprintf(buf, "read line %d failed (5)", i);
            judge_exit(0, buf);
        }
    }
    if (fscanf(fout, "%s", buf) == 1) {
        judge_exit(0, "extra output");
    }

    for (int tid = 0; ; tid ++) {
        int a = test_cases[tid][0], b = test_cases[tid][1];
        if (a == -1 || b == -1) break;
        for (int i = 0; i < 26; i ++) {
            var[i] = 0;
        }
        var[0] = a, var[1] = b;
        for (int i = 1; i <= N; i ++) {
            u64 y = ins[i].y ? var[ins[i].y - 'A'] : ins[i].vy;
            u64 z = ins[i].z ? var[ins[i].z - 'A'] : ins[i].vz;
            u64 &x = var[ins[i].x - 'A'];
            if (ins[i].o == 'a') {
                x = y + z;
            } else if (ins[i].o == 'm') {
                x = y * z;
            } else {
                x = y % P1;
            }
        }
        int c = 1ll * a * b % P2;
        if (var['C' - 'A'] != c) {
            sprintf(buf, "wrong answer on test_cases[%d]", tid);
            judge_exit(0, buf);
        }
    }
    judge_exit(1, "ok");
    return 0;
}