#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;
int N;
int L[MAX_N], F[MAX_N];
int id[MAX_N];  //存原始编号的序列，即需要输出的答案

bool cmp(int id1, int id2) {
    if (L[id1] * F[id1] != L[id2] * F[id2]) {
        return L[id1] * F[id1] > L[id2] * F[id2];
    }
    return id1 < id2;   //如果L*F相等，比较原始编号，保证稳定
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &L[i], &F[i]);
        id[i] = i;
    }
    sort(id + 1, id + 1 + N, cmp);
    for (int i = 1; i <= N; i ++) {
        printf("%d ", id[i]);
    }
    return 0;
}