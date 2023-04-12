#include <bits/stdc++.h>
#include "guess.h"

using namespace std;

void quitf(const char* rep) {
    printf("%s\n", rep);
    exit(0);
}

namespace nodgdakioi_NODGDAKIOI_nODgdaKIOi_NOdgDAKioI {
    int subtask_id, N, Q, a[105];
    int ask_gcd(int i, int j) {
        if (i < 1 || i > N) quitf("ask_gcd: i out of range");
        if (j < 1 || j > N) quitf("ask_gcd: j out of range");
        if (i == j) quitf("ask_gcd: i == j");
        if (++ Q > 3 * N) quitf("ask to much");
        return __gcd(a[i], a[j]);
    }
    long long ask_lcm(int i, int j, int k) {
        if (i < 1 || i > N) quitf("ask_lcm: i out of range");
        if (j < 1 || j > N) quitf("ask_lcm: j out of range");
        if (k < 1 || k > N) quitf("ask_lcm: k out of range");
        if (i == j || i == k || j == k) quitf("ask_lcm: i==j||i==k||j==k");
        if (++ Q > 3 * N) quitf("ask to much");
        long long b = 1ll * a[i] / __gcd(a[i], a[j]) * a[j];
        long long c = 1ll * b / __gcd(b, (long long)a[k]) * a[k];
        return c;
    }
    void answer(vector<int> b) {
        if ((int)b.size() != N) quitf("answer: vector.size != N");
        for (int i = 1; i <= N; i ++) {
            if (b[i - 1] != a[i]) {
                static char buf[1000];
                sprintf(buf, "answer: A[i]=%d, but your answer is %d", a[i], b[i - 1]);
                quitf(buf);
            }
        }
        quitf("answer: OK.");
    }
    void main() {
        if (scanf("%d%d", &subtask_id, &N) != 2) quitf("input line 1 error");
        if (subtask_id < 0 || subtask_id > 4) quitf("input: subtask_id out of range");
        if (N < 4 || N > 100) quitf("input: N out of range");
        for (int i = 1; i <= N; i ++) {
            if (scanf("%d", &a[i]) != 1) quitf("input: line 2 error");
            if (a[i] < 1 || a[i] > 1e6) quitf("input: a[i] out of range");
        }
        guess(subtask_id, N);
        quitf("main: where are the answer?\n");
    }
}

int ask_gcd(int i, int j) {
    return nodgdakioi_NODGDAKIOI_nODgdaKIOi_NOdgDAKioI::ask_gcd(i, j);
}
long long ask_lcm(int i, int j, int k) {
    return nodgdakioi_NODGDAKIOI_nODgdaKIOi_NOdgDAKioI::ask_lcm(i, j, k);
}
void answer(vector<int> b) {
    nodgdakioi_NODGDAKIOI_nODgdaKIOi_NOdgDAKioI::answer(b);
}
int main() {
    nodgdakioi_NODGDAKIOI_nODgdaKIOi_NOdgDAKioI::main();
    return 0;
}