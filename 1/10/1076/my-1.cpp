#include <cstdio>

using namespace std;

const int MAX_N = 24 + 5;

const int num_cost[10] = {
    6,  //0
    2,  //1
    5,  //2
    5,  //3
    4,  //4
    5,  //5
    6,  //6
    3,  //7
    7,  //8
    6,  //9
};

int N;
int ans;

void dfs_check(int n, int a, int b) {
    int c = a + b;
    int cost = c == 0 ? num_cost[c] : 0;
    while (c != 0) {
        cost += num_cost[c % 10];
        c /= 10;
    }
    if (cost == n) {
        //printf("%d + %d = %d\n", a, b, a + b);
        ans ++;
    }
}

void dfs_b(int n, int a, int b) {
    if (b == 0 && n > num_cost[0]) {
        dfs_check(n - num_cost[0], a, b);
    } else if (b > 0) {
        dfs_check(n, a, b);
    }
    for (int i = b == 0; i <= 9; i ++) {
        if (n >= num_cost[i]) {
            dfs_b(n - num_cost[i], a, b * 10 + i);
        }
    }
}

void dfs_a(int n, int a) {
    if (a == 0 && n > num_cost[0]) {
        dfs_b(n - num_cost[0], a, 0);
    } else if (a > 0) {
        dfs_b(n, a, 0);
    }
    for (int i = a == 0; i <= 9; i ++) {
        if (n >= num_cost[i]) {
            dfs_a(n - num_cost[i], a * 10 + i);
        }
    }
}

int main() {
    scanf("%d", &N);
    ans = 0;
    dfs_a(N - 4, 0);
    printf("%d\n", ans);
    return 0;
}