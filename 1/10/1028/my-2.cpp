#include <cstdio>

const int MAX_N = 10 + 5;

int N;
char a[MAX_N][MAX_N];
char b[MAX_N][MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%s", b[i] + 1);
    }
    //1
    int flag = 0;
    for (int i = 1; i <= N && flag == 0; i ++) {
        for (int j = 1; j <= N && flag == 0; j ++) {
            if (a[i][j] != b[j][N + 1 - i]) {
                flag = 1;
            }
        }
    }
    if (flag == 0) {
        printf("1\n");
    }
    //2
    for (int i = 1; i <= N && flag == 1; i ++) {
        for (int j = 1; j<= N && flag == 1; j ++) {
            if (a[i][j] != b[N + 1 - i][N + 1 - j]) {
                flag = 2;
            }
        }
    }
    if (flag == 1) {
        printf("2\n");
    }
    //3
    for (int i = 1; i <= N && flag == 2; i ++) {
        for (int j = 1; j <= N && flag == 2; j ++) {
            if (a[i][j] != b[N + 1 - j][i]) {
                flag = 3;
            }
        }
    }
    if (flag == 2) {
        printf("3\n");
    }
    //4
    for (int i = 1; i <= N && flag == 3; i ++) {
        for (int j = 1; j <= N && flag == 3; j ++) {
            if (a[i][j] != b[i][N + 1 - j]) {
                flag = 4;
            }
        }
    }
    if (flag == 3) {
        printf("4\n");
    }
    //5
    for (int i = 1; i <= N && flag == 4; i ++) {
        for (int j = 1; j <= N && flag == 4; j ++) {
            if (a[i][j] != b[N + 1 - j][N + 1 - i]) {
                flag = 5;
            }
        }
    }
    if (flag == 4) {
        printf("5\n");
    }
    for (int i = 1; i <= N && flag == 5; i ++) {
        for (int j = 1; j <= N && flag == 5; j ++) {
            if (a[i][j] != b[N + 1 - i][j]) {
                flag = 6;
            }
        }
    }
    if (flag == 5) {
        printf("5\n");
    }
    for (int i = 1; i <= N && flag == 6; i ++) {
        for (int j = 1; j <= N && flag == 6; j ++) {
            if (a[i][j] != b[j][i]) {
                flag = 7;
            }
        }
    }
    if (flag == 6) {
        printf("5\n");
    }
    //6
    for (int i = 1; i <= N && flag == 7; i ++) {
        for (int j = 1; j <= N && flag == 7; j ++) {
            if (a[i][j] != b[i][j]) {
                flag = 8;
            }
        }
    }
    if (flag == 7) {
        printf("6\n");
    }
    if (flag == 8) {
        printf("7\n");
    }
    return 0;
}