const int TaskId = 0x0;

#include <cstdio>
#include <cstdlib>

using namespace std;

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

int K, T;
u128 Msg[MAX_T];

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
    gen_all();
    printf("send\n");
    printf("%d %d %d\n", TaskId, K, T);
    for (int i = 0; i < T; i ++) {
        write_u128(Msg[i]);
        printf("\n");
    }
    return 0;
}