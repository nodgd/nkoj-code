#include <bits/stdc++.h>

using namespace std;


void gen_one(string fn) {
    FILE *f1 = fopen(("CR200J/" + fn + ".in").c_str(), "r");
    FILE *f2 = fopen(("CR200J_new/" + fn + ".in").c_str(), "w");
    if (!f1 || !f2) printf("ERROR: fn=%s\n", fn.c_str());
    int Id, N, Q;
    assert(fscanf(f1, "%d%d%d", &Id, &N, &Q) == 3);
    fprintf(f2, "%d %d %d\n", Id, N, Q);
    assert(1 <= Id && Id <= 25);
    assert(1 <= N && N <= 2000);
    assert(1 <= Q && Q <= 500000);
    for (int i = 1; i <= N; i ++) {
        int t, a, b, c;
        assert(fscanf(f1, "%d%d%d%d", &t, &a, &b, &c) == 4);
        fprintf(f2, "%d %d %d %d\n", t, a, b, c);
        assert(1 <= t && t <= 1e9);
        assert(1 <= a && a <= 1e9);
        assert(1 <= b && b <= 1e9);
        assert(1 <= c && c <= 1e9 && c % 2 == 0);
    }
    for (int i = 1; i <= Q; i ++) {
        int s, p;
        assert(fscanf(f1, "%d%d", &s, &p) == 2);
        s = abs(s);
        fprintf(f2, "%d %d\n", s, p);
        assert(1 <= s && s <= 1e9);
        assert(1 <= p && p <= 1e9);
    }
    fclose(f1), fclose(f2);

    static char buf[10000];
    sprintf(buf, "std1.exe < CR200J_new/%s.in > std1.out", fn.c_str());
    system(buf);
    sprintf(buf, "std2.exe < CR200J_new/%s.in > std2.out", fn.c_str());
    system(buf);
    sprintf(buf, "fc std1.out std2.out");
    system(buf);
    sprintf(buf, "cp std1.out CR200J_new/%s.out", fn.c_str());
    system(buf);
}

int main() {
    static char fn[1000];
    for (int i = 1; i <= 25; i ++) {
        gen_one("CR200J" + to_string(i));
    }
    for (int i = 1; i <= 5; i ++) {
        gen_one("ex_CR200J" + to_string(i));
    }
    return 0;
}