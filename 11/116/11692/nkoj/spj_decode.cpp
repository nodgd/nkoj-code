const int TaskId = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.10lf\n", sco);
#ifdef DEBUG
    printf("%s\n", rep);
#endif
    exit(0);
}

typedef __uint128_t u128;
u128 rand_u128() {
    u128 x = 0;
    for (int i = 0; i < 9; i ++) {
        x = x << 15 ^ rand();
    }
    return x;
}
u128 read_u128() {
    static char s[100];
    scanf("%s", s);
    u128 x = 0;
    for (int i = 0; s[i]; i ++) {
        x = x * 10 + (s[i] - '0');
    }
    return x;
}
void write_u128(u128 x) {
    static char s[100];
    s[99] = 0;
    int m = 99;
    if (x == 0) s[-- m] = '0';
    for (; x; x /= 10) {
        s[-- m] = x % 10 + '0';
    }
    printf("%s", s + m);
}

const int MAX_T = 1000 + 5;
const int MAX_N = 4000 + 5;
int TaskId_, K, T, N;
int Id[MAX_T];
u128 Msg[MAX_T], msg[MAX_T];

void gen_all() {
    srand(11692 + TaskId);
    if (TaskId == 0) {
        K = 6, T = 1;
        // Msg[0] = 97429867398990605044182047185430790478;
        Msg[0] = (u128)5281683694948011861ull << 64 | 3195384480471073102ull;
    } else {
        K = 20, T = 1000;
        u128 M = ~(u128)0;
        if (TaskId == 1) M = (1 << 10) - 1;
        if (TaskId == 2) M = (1 << 20) - 1;
        if (TaskId == 3) K = 1;
        if (TaskId == 4) K = 2;
        if (TaskId == 5) K = 5;
        if (TaskId == 6) K = 7;
        if (TaskId == 7) K = 10;
        if (TaskId == 8) K = 14;
        for (int i = 0, ok; i < T; i += ok) {
            if (i == 0) Msg[i] = 0;
            else if (i == 1) Msg[i] = ~(u128)0;
            else if (i == 2) Msg[i] = (u128)0xff00ff00ff00ff00 << 64 | 0xff00ff00ff00ff00;
            else if (i == 3) Msg[i] = (u128)0x0f0f0f0f0f0f0f0f << 64 | 0x0f0f0f0f0f0f0f0f;
            else if (i == 4) Msg[i] = (u128)0x5555555555555555 << 64 | 0x5555555555555555;
            else if (i == 5) Msg[i] = (u128)0x6666666666666666 << 64 | 0x6666666666666666;
            else if (i == 6) Msg[i] = (u128)0xaaaaaaaaaaaaaaaa << 64 | 0xaaaaaaaaaaaaaaaa;
            else if (i == 7) Msg[i] = (u128)0x8421842184218421 << 64 | 0x8421842184218421;
            else if (i == 8) Msg[i] = (u128)0x7bde7bde7bde7bde << 64 | 0x7bde7bde7bde7bde;
            else Msg[i] = rand_u128();
            Msg[i] &= M;
            ok = 1;
            for (int j = 0; j < i && ok; j ++) {
                ok &= Msg[i] != Msg[j];
            }
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    if (fscanf(fin, "%s", buf) != 1 || strcmp(buf, "receive")) {
        quitf(0, "failed on 1st round");
    }
    fscanf(fin, "%d%d%d", &TaskId_, &K, &T);
    if (TaskId != TaskId_) {
        quitf(0, "judge error, TaskId");
    }
    for (int tid = 0; tid < T; tid ++) {
        fscanf(fin, "%s", buf);
        N = strlen(buf);

        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "invalid output, read __uint128_t");
        }
        int len = strlen(buf);
        if (len < 1 || len >= 40) {
            quitf(0, "invalid outout, __uint128_t length");
        } 
        u128 x = 0;
        for (int i = 0; buf[i]; i ++) {
            if (buf[0] < '0' || buf[i] > '9') {
                quitf(0, "invalid output, not digit");
            }
            x = x * 10 + (buf[i] - '0');
        }
        msg[tid] = x;
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    
    srand(0x11692 + TaskId);
    for (int i = 0; i < T; i ++) {
        int j = rand() % (i + 1);
        Id[i] = Id[j], Id[j] = i;
    }
    gen_all();
    for (int tid = 0; tid < T; tid ++) {
        if (Msg[Id[tid]] != msg[tid]) {
            quitf(0, "wrong answer, Msg != msg");
        }
    }

    int Ck = 0;
    if (TaskId <= 2) Ck = 4000;
    if (TaskId == 3) Ck = 206;
    if (TaskId == 4) Ck = 284;
    if (TaskId == 5) Ck = 485;
    if (TaskId == 6) Ck = 605;
    if (TaskId == 7) Ck = 773;
    if (TaskId == 8) Ck = 983;
    if (TaskId == 9) Ck = 1277;
    int n = Ck;
    int Ck1 = Ck * 1.1;

    double sco = 1;
    for (; n < N && n < Ck + 5; n ++) {
        sco -= 0.02;
    }
    for (; n < N && n < Ck1; n ++) {
        sco -= 4.0 / Ck;
    }
    for (; n < N; n ++) {
        sco -= 0.4 / Ck;
    }
    if (sco < 0.01) sco = 0.01;
    sprintf(buf, "ok, n=%d Ck=%d\n", N, Ck);
    quitf(sco, buf);
    return 0;
}