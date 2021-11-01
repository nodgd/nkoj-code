#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

typedef unsigned int u32;

FILE *fin, *fout, *fsco, *frep;
int full_score;
void judge_exit(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    // fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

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

    judge_exit(full_score, "ok");
    return 0;
}