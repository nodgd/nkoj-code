#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

typedef unsigned int u32;

FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    u32 a1, b1, a2, b2, a3, b3, a4, b4, s, s1;
    fscanf(fin, "%u%u%u%u%u%u%u%u%u", &a1, &b1, &a2, &b2, &a3, &b3, &a4, &b4, &s1);

    if (fscanf(fout, "%u", &s) != 1) {
        judge_exit(0, "invalid output");
    }
    s += s >> a1 & b1;
    s += s << a2 & b2;
    s ^= s >> a3 & b3;
    s ^= s << a4 | b4;
    if (s != s1) {
        judge_exit(0, "wrong answer");
    }

    judge_exit(1, "ok");
    return 0;
}