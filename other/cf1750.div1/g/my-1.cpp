#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, P;
int a[MAX_N], ap[MAX_N];
int c[MAX_N][MAX_N], fac[MAX_N];
int K, vis[MAX_N], fath[MAX_N], siz[MAX_N];
int ans[MAX_N], f[MAX_N];


int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}
void merge(int i, int j) {
    i = get_fath(i), j = get_fath(j);
    if (i != j) {
        K --;
        fath[j] = i;
        siz[i] += siz[j];
    }
}
void erase(int x) {
    K ++, vis[x] = 1;
    if (x > 1 && vis[x - 1]) {
        merge(x - 1, x);
    }
    if (x < N && vis[x + 1]) {
        merge(x, x + 1);
    }
}

int main() {
    scanf("%d%d", &N, &P);
    a[0] = -1;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        ap[i] = ap[i - 1] + (a[i] != a[i - 1] + 1);
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i, siz[i] = 1;
    }
    c[0][0] = fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        c[i][0] = 1;
        fac[i] = 1ll * fac[i - 1] * i % P;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    for (int i = N; i >= 1; i --) {
        erase(a[i]);
        int x = a[i - 1] + 1;
        if (x < a[i] && vis[x]) {
            if (1) {
                int sz = siz[get_fath(x)];
                int F = (N - i - sz) - (K - 1);
                for (int j = 0; j <= F; j ++) {
                    f[j] = 1ll * c[F][j] * fac[K - 1 + j] % P;
                }
                f[F + 1] = 0;
                for (int j = 0; j <= F; j ++) {
                    f[j] -= f[j + 1];
                    f[j] += f[j] < 0 ? P : 0;
                    int k = ap[i - 1] + (K - 1 + j);
                    ans[k] += f[j];
                    ans[k] -= ans[k] >= P ? P : 0;
                }
            }
            if (2) {
                int F = 
            }

        }

    }




}