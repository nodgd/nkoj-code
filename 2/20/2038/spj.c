#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_N 1005
#define MAX_V 501000

int n, ans, N;
char vis[MAX_V];

void judge_exit(int score) {
    printf("%d\n", score);
    exit(0);
}

void read_input() {
    FILE* f = fopen("INPUT.TXT", "r");
    fscanf(f, "%d", &n);
    fclose(f);
    ans = 1;
    for (int i = 2; i <= n; i ++) {
        ans += i + (i & 1);
    }
}

void read_user_output() {
    FILE* f = fopen("OUTPUT.TXT", "r");
    if (fscanf(f, "%d", &N) != 1) {
        fprintf(stderr, "A\n");
        judge_exit(0);
    }
    if (N != ans) {
        fprintf(stderr, "B\n");
        judge_exit(0);
    }
    for (int i = 1; i <= n; i ++) {
        int x, y;
        if (fscanf(f, "%d", &x) != 1) {
            fprintf(stderr, "C\n");
            judge_exit(0);
        }
        if (x < 1 || x > N || vis[x]) {
            fprintf(stderr, "D\n");
            judge_exit(0);
        }
        vis[x] = 1;
        while (x) {
            if (fscanf(f, "%d", &y) != 1) {
                fprintf(stderr, "E\n");
                judge_exit(0);
            }
            if (y == 0) {
                break;
            }
            if (y <= x || y > N || vis[y]) {
                fprintf(stderr, "F\n");
                judge_exit(0);
            }
            vis[y] = 1;
            int t = sqrt(x + y) + 0.1;
            if (t * t != x + y) {
                fprintf(stderr, "G\n");
                judge_exit(0);
            }
            x = y;
        }
    }
    fclose(f);
    for (int i = 1; i <= N; i ++) {
        if (!vis[i]) {
            fprintf(stderr, "H\n");
            judge_exit(0);
        }
    }
    judge_exit(1);
}


int main() {
    read_input();
    read_user_output();
    return 0;
}