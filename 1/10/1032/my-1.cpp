#include <cstdio>

using namespace std;

const int MAX_N = 10000 + 5;

int N, M;
int a[MAX_N];
void my_swap(int &a, int &b) {
    int t = a;
    a = b;
    b = t;
}
bool my_next_permutation() {
    int i, j;
    for (i = N - 1; i >= 1 && a[i] >= a[i + 1]; i --);
    if (i < 1) return false;
    for (j = N; j > i && a[i] >= a[j]; j --);
    my_swap(a[i], a[j]);
    for (i ++, j = N; i < j; i ++, j --) my_swap(a[i], a[j]);
    return true;
}
int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) scanf("%d", &a[i]);
    for (int i = 1; i <= M; i ++) my_next_permutation();
    for (int i = 1; i <= N; i ++) printf("%d%c", a[i], i < N ? ' ' : '\n');
    return 0;
}