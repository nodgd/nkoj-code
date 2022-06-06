#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9382);
int pid;
char fn[100];

const int MAX_N = 100 + 5;
const int MAX_SN = 100;
int SN, a[MAX_N];
vector<vector<int>> A;

void gen_write() {
    if (!SN) return;
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", (int)A.size());
    for (auto a: A) {
        int n = a.size() >> 1;
        fprintf(f, "%d\n", n);
        for (int i = 0; i < n; i ++) {
            fprintf(f, "%d%c", a[i], i + 1 < n ? ' ' : '\n');
        }
        for (int i = 0; i < n; i ++) {
            fprintf(f, "%d%c", a[i + n], i + 1 < n ? ' ' : '\n');
        }
    }
    fclose(f);
    SN = 0;
    A.clear();
}
void gen_one(vector<int> a) {
    int n = a.size() >> 1;
    if (SN + n > MAX_SN) gen_write();
    A.push_back(a);
    SN += n;
}

void gen_all(int n) {
    for (int i = 1; i <= n << 1; i ++) a[i] = i;
    do {
        gen_one(vector<int>(a + 1, a + 1 + n + n));
    } while (next_permutation(a + 1, a + 1 + n + n));
    gen_write();
}
void gen_rand(int n, int t) {
    for (int i = 1; i <= n << 1; i ++) a[i] = i;
    for (int i = 1; i <= t; i ++) {
        shuffle(a + 1, a + 1 + n + n, Rand);
        gen_one(vector<int>(a + 1, a + 1 + n + n));
    }
    gen_write();
}

int main() {
    gen_all(2);
    gen_all(3);
    gen_rand(4, 200);
    gen_rand(10, 50);
    gen_rand(20, 20);
    gen_rand(50, 20);
    return 0;
}