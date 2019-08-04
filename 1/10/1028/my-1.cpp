#include <cstdio>
#include <cstring>

using namespace std;

const int MAX_N = 10 + 5;

int n;

void read(char a[][MAX_N]) {
    for (int i = 0; i < n; i ++) {
        scanf("%s", a[i]);
    }
}

void rotate_90(char a[][MAX_N]) {
    char b[MAX_N][MAX_N];
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < n; j ++) {
            b[j][n - 1 - i] = a[i][j];
        }
    }
    for (int i = 0; i < n; i ++) {
        strncpy(a[i], b[i], n);
    }
}

void reflect(char a[][MAX_N]) {
    char b[MAX_N][MAX_N];
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < n; j ++) {
            b[i][n - j - 1] = a[i][j];
        }
    }
    for (int i = 0; i < n; i ++) {
        strncpy(a[i], b[i], n);
    }
}

bool compare(char a[][MAX_N], char b[][MAX_N]) {
    for (int i = 0; i < n; i ++) {
        if (strcmp(a[i], b[i])) {
            return false;
        }
    }
    return true;
}

int check(char a[][MAX_N], char b[][MAX_N]) {
    bool same = compare(a, b);
    for (int i = 1; i <= 3; i ++ ) {
        rotate_90(a);
        if (compare(a, b)) {
            return i;
        }
    }
    rotate_90(a);
    reflect(a);
    if (compare(a, b)) {
        return 4;
    }
    for (int i = 1; i <= 3; i ++ ) {
        rotate_90(a);
        if (compare(a, b)) {
            return 5;
        }
    }
    return same ? 6 : 7;
}

int main() {
    char a[MAX_N][MAX_N] = {};
    char b[MAX_N][MAX_N] = {};
    scanf("%d", &n);
    read(a);
    read(b);
    printf("%d\n", check(a, b));
    return 0;
}