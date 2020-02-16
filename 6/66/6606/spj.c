#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long u64;
typedef __uint128_t u128;

u64 power_mod(u64 a, u64 b, u64 p) {
    u64 c = 1;
    while (b) {
        if (b & 1) {
            c = (u128) c * a % p;
        }
        a = (u128) a * a % p;
        b >>= 1;
    }
    return c;
}

int is_prime(u64 p) {
    static const u64 mr_base[5] = {2, 3, 5, 7, 11};
    if (p <= 6) {
        return p == 2 || p == 3 || p == 5;
    }
    int pb = __builtin_ctzll(p - 1);
    u64 pa = p - 1 >> pb;
    for (int k = 0; k < 5; k ++) {
        u64 b = mr_base[k];
        if (b >= p) {
            return 1;
        }
        u64 t = power_mod(b, pa, p);
        for (int i = 1; i <= pb && t != 1; i ++) {
            u64 nt = (u128) t * t % p;
            if (nt == 1 && t != p - 1) {
                return 0;
            }
            t = nt;
        }
        if (t != 1) {
            return 0;
        }
    }
    return 1;
}

void judge_exit(int score, const char* msg) {
    printf("%d\n", score);
    fprintf(stderr, "%s\n", msg);
    exit(0);
}

u64 A, B;
int n, ans;
u64 x[30 + 5];
char buf[1 << 10];

int std_solve(u64 a, u64 b) {
    if (a == 2) {
        if (is_prime(b - a)) {
            return 1;
        } else if (is_prime(b + 2)) {
            return 1;
        } else if (is_prime(b - 2) && is_prime(b - 2 - a)) {
            return 1;
        } else {
            return 0;
        }
    } else if (b == 2) {
        return std_solve(b, a);
    } else {
        if (abs(a - b) == 2) {
            return 1;
        } else {
            return std_solve(a, 2) && std_solve(2, b);
        }
    }
}

void read_input() {
    FILE* f = fopen("INPUT.TXT", "r");
    fscanf(f, "%llu%llu", &A, &B);
    fclose(f);
    ans = std_solve(A, B);
}

void read_user_output() {
    FILE* f = fopen("OUTPUT.TXT", "r");
    if (fscanf(f, "%d", &n) != 1) {
        judge_exit(0, "输出没有n");
    }
    if (ans == 0) {
        if (n != -1) {
            judge_exit(0, "错误的方案，期望得到无解");
        }
        judge_exit(1, "答案正确(无解)");
    }
    if (n < 2 || n > 30) {
        judge_exit(0, "输出的n超出接受范围");
    }
    for (int i = 1; i <= n; i ++) {
        if (fscanf(f, "%llu", &x[i]) != 1) {
            judge_exit(0, "输出数据不足");
        }
        if (x[i] < 2 || x[i] > 1000000000000000ull) {
            sprintf(buf, "数值超出接受范围:%llu", x[i]);
            judge_exit(0, buf);
        }
    }
    if (x[1] != A || x[n] != B) {
        judge_exit(0, "首相末项错误");
    }
    for (int i = 2; i <= n; i ++) {
        if (i < n && !is_prime(x[i])) {
            sprintf(buf, "第%d项数值不是质数:%llu", i, x[i]);
            judge_exit(0, buf);
        }
        u64 dx = x[i - 1] < x[i] ? x[i] - x[i - 1] : x[i - 1] - x[i];
        if (!is_prime(dx)) {
            sprintf(buf, "第%d,%d项差值不是质数:%llu,%llu:%llu", i - 1, i, x[i - 1], x[i], dx);
            judge_exit(0, buf);
        }
    }
    judge_exit(1, "答案正确(合法方案)");
}

int main() {
    read_input();
    read_user_output();
    return 0;
}