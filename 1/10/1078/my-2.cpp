#include <cstdio>

using namespace std;

int N;
int ans_cnt;

void solve(int n, char a, char b, char c) {
    if (n == 0) {
        return;
    }
    solve(n - 1, a, c, b);
    ans_cnt ++;
    printf("%c TO %c\n", a, c);
    solve(n - 1, b, a, c);
}

int main() {
    scanf("%d", &N);
    ans_cnt = 0;
    solve(N, 'A', 'B', 'C');
    printf("%d\n", ans_cnt);
    return 0;
}