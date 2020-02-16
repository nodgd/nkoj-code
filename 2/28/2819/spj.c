#include <stdio.h>
#include <stdlib.h>

#define MAX_N 30005
#define MAX_M 100005

int N, M;
int e[MAX_M][2];
int s[MAX_N], pos[MAX_N];

void judge_exit(int score, const char *s) {
    printf("%d\n", score);
    fprintf(stderr, "%s\n", s);
    exit(0);
}

void quick_sort(int l, int r) {
    int m[2] = {
        e[l + r >> 1][0],
        e[l + r >> 1][1]
    };
    int i = l, j = r;
    while (i <= j) {
        while (e[i][0] < m[0] || e[i][0] == m[0] && e[i][1] < m[1]) {
            i ++;
        }
        while (m[0] < e[j][0] || m[0] == e[j][1] && m[1] < e[j][1]) {
            j --;
        }
        if (i <= j) {
            int tmp = e[i][0];
            e[i][0] = e[j][0];
            e[j][0] = tmp;
            tmp = e[i][1];
            e[i][1] = e[j][1];
            e[j][1] = tmp;
            i ++;
            j --;
        }
    }
    if (l < j) {
        quick_sort(l, j);
    }
    if (i < r) {
        quick_sort(i, r);
    }
}

void read_input() {
    FILE* f = fopen("INPUT.TXT", "r");
    fscanf(f, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        fscanf(f, "%d%d", &e[i][0], &e[i][1]);
    }
    fclose(f);
    quick_sort(1, M);
}

int binary_search(int x, int y) {
    int l = 1, r = M;
    while (l < r) {
        int mid = l + r >> 1;
        if (e[mid][0] < x || e[mid][0] == x && e[mid][1] < y) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return e[l][0] == x && e[l][1] == y;
}

void read_user_output() {
    FILE* f = fopen("OUTPUT.TXT", "r");
    for (int i = 1; i <= N; i ++) {
        if (fscanf(f, "%d", &s[i]) != 1) {
            judge_exit(0, "输出数据不足");
        }
        if (s[i] < 1 || s[i] > N) {
            judge_exit(0, "编号超出范围");
        }
        if (pos[s[i]]) {
            judge_exit(0, "输出重复编号");
        }
        pos[s[i]] = i;
    }
    fclose(f);
    for (int i = 1; i < N; i ++) {
        if (binary_search(s[i], s[i + 1])) {
            judge_exit(0, "方案不合法");
        }
    }
    judge_exit(1, "答案正确");
}

int main() {
    read_input();
    read_user_output();
    return 0;
}