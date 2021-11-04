#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

mt19937 Rand;

u32 a1, b1, a2, b2, a3, b3, a4, b4, s0, s1;

void gen(int cid, string ty) {
    a1 = Rand() % 31 + 1;
    a2 = Rand() % 31 + 1;
    a3 = Rand() % 31 + 1;
    a4 = Rand() % 31 + 1;
    b1 = ty[0] == '2' ? Rand() : ty[0] == '0' ? 0 : 0xffffffff;
    b2 = ty[1] == '2' ? Rand() : ty[1] == '0' ? 0 : 0xffffffff;
    b3 = ty[2] == '2' ? Rand() : ty[2] == '0' ? 0 : 0xffffffff;
    b4 = ty[3] == '2' ? Rand() : ty[3] == '0' ? 0 : 0xffffffff;
    s0 = Rand();
    s1 = s0;
    s1 += s1 >> a1 & b1;
    s1 += s1 << a2 & b2;
    s1 ^= s1 >> a3 & b3;
    s1 ^= s1 << a4 | b4;

    static char buf[100];
    sprintf(buf, "data/%d.in", cid);
    FILE *f = fopen(buf, "w");
    fprintf(f, "%u %u\n", a1, b1);
    fprintf(f, "%u %u\n", a2, b2);
    fprintf(f, "%u %u\n", a3, b3);
    fprintf(f, "%u %u\n", a4, b4);
    fprintf(f, "%u\n", s1);
    fclose(f);

    sprintf(buf, "data/%d.ans", cid);
    f = fopen(buf, "w");
    fprintf(f, "%u\n", s0);
    fclose(f);
}

int main() {
    Rand.seed(0x20211101);
    int cid = 0;

    gen(++ cid, "2001");
    gen(++ cid, "0201");
    gen(++ cid, "0021");
    gen(++ cid, "0002");

    gen(++ cid, "2201");
    gen(++ cid, "2201");
    gen(++ cid, "0022");
    gen(++ cid, "0022");

    gen(++ cid, "2222");
    gen(++ cid, "2222");
    return 0;
}