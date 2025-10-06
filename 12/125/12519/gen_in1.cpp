#include <bits/stdc++.h>

using namespace std;

char fn[1000], buf[1000];
struct Data {
    int n, m, t, ex[50005], ey[50005];
    Data() {
        memset(this, 0, sizeof(*this));
    }
    bool operator <(const Data &d) const {
        return n < d.n || n == d.n && m < d.m;
    }
};
vector<Data> all;
int T, N, M, Q, D;

int main() {
    FILE *fls = fopen("ls.txt", "r");
    while (fscanf(fls, "%s", fn) != -1) {
        FILE *fin = fopen(fn, "r");
        int n, m, t;
        while (fscanf(fin, "%d%d%d", &n, &m, &t) == 3) {
            all.push_back(Data());
            Data &data = all.back();
            data.n = n, data.m = m, data.t = t;
            for (int i = 0; i <= m; i ++) {
                fscanf(fin, "%d%d", &data.ex[i], &data.ey[i]);
            }
        }
        fclose(fin);
    }
    fclose(fls);

    T = all.size();
    printf("label %d\n", T);
    for (Data &data: all) {
        N += data.n, M += data.m;
        printf("%d %d %d\n", data.n, data.m, data.t);
        for (int i = 0; i < data.m; i ++) {
            printf("%d %d\n", data.ex[i], data.ey[i]);
        }
    }
    fprintf(stderr, "T=%d,N=%d,M=%d\n", T, N, M);
    return 0;
}