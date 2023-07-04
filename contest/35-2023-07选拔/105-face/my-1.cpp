#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, M, S, C;
char a[MAX_N];

bool f(char t) {
    return t == ':' || t == '=';
}
bool g(char t) {
    return t == '-' || t == '=';
}
void s(char t[]) {
    if (t[0] == '(') S += f(t[1]);
    if (t[1] == ')') S += f(t[0]);
    if (t[0] == '(') S += g(t[1]) && f(t[2]) && t[1] != t[2];
    if (t[2] == ')') S += g(t[1]) && f(t[0]) && t[1] != t[0];
}
void c(char t[]) {
    if (t[0] == ')') C += f(t[1]);
    if (t[1] == '(') C += f(t[0]);
    if (t[0] == ')') C += g(t[1]) && f(t[2]) && t[1] != t[2];
    if (t[2] == '(') C += g(t[1]) && f(t[0]) && t[1] != t[0];
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a + 1);
        for (int j = 1; j <= M; j ++) {
            if (a[j] == '>') a[j] = ')';
            if (a[j] == 'D') a[j] = ')';
            if (a[j] == '<') a[j] = '(';
            if (a[j] == ';') a[j] = ':';
            if (a[j] == 'i') a[j] = ':';
        }
        for (int j = 1; j <= M; j ++) {
            s(a + j), c(a + j);
        }
    }
    printf("%d\n%d\n", S, C);
    return 0;
}