#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 40000 + 15;

int A, B, C;
char s[MAX_N];
int a[MAX_N], b[MAX_N], c[MAX_N];

void read233(int &len, int v[]) {
    scanf("%s", s);
    len = strlen(s);
    for (int i = 0; i < len; i++) {
        v[i] = s[len - 1 - i] - '0';
    }
    for (int i = 0; i < len; i += 3) {
        v[i] += v[i + 2] * 6 + v[i + 1] * 2;
        v[i + 2] = v[i + 1] = 0;
    }
    for (; len > 0 && !v[len]; len --);
}
void write233(int len, int v[]) {
    for (int i = len; i >= 0; i -= 3) {
        v[i + 2] = v[i] / 6;
        v[i + 1] = v[i] % 6 / 2;
        v[i] %= 2;
    }
    for (len += 2; len > 0 && !v[len]; len --);
    for (int i = len; i >= 0; i --) {
        printf("%d", v[i]);
    }
    printf("\n");
}

int main() {
    read233(A, a);
    read233(B, b);
    C = A + B;
    for (int i = 0; i <= A; i += 3) {
        for (int j = 0; j <= B; j += 3) {
            c[i + j] += a[i] * b[j];
        }
    }
    for (int i = 0; i <= C || c[i]; i += 3) {
        C = max(C, i);
        c[i + 3] += c[i] / 18;
        c[i] %= 18;
    }
    write233(C, c);
    return 0;
}