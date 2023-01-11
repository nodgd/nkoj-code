#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101b);
int sid, pid;
char fn[100];

void gen_one(int n, int k) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", n, k);
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(4, 2);
    gen_one(9, 4);
    gen_one(3, 1);
    gen_one(10, 5e6);

    sid = 2, pid = 0;
    gen_one(861, 9);
    gen_one(715, 1);
    gen_one(766, 6);
    gen_one(196, 38);
    gen_one(171, 1);
    gen_one(11, 3);
    gen_one(136, 3);
    gen_one(1e3, 5e6);

    sid = 3, pid = 0;
    gen_one(418736, 10);
    gen_one(241704, 2);
    gen_one(2148, 94);
    gen_one(264971, 377);
    gen_one(253537, 772);
    gen_one(27398, 33831);
    gen_one(498727, 98529);
    gen_one(499897, 211429);
    gen_one(496543, 87);
    gen_one(492788, 869);
    gen_one(5e5, 1);
    gen_one(5e5, 5);
    gen_one(5e5, 5e5);

    sid = 4, pid = 0;
    gen_one(393540, 832);
    gen_one(1901744, 1);
    gen_one(3105527, 1098);
    gen_one(1666847, 16996);
    gen_one(1313587, 816063);
    gen_one(1206220, 291);
    gen_one(4942798, 2777958);
    gen_one(4911345, 3107);
    gen_one(4990455, 14);
    gen_one(5e6, 1);
    gen_one(5e6, 2);
    gen_one(5e6, 5);
    gen_one(5e6, 10);
    gen_one(5e6, 100);
    gen_one(5e6, 5e5);


}