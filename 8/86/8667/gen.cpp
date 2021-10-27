#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
int A, B, N;
i64 len, L, R;

const int MAX_N = 300000 + 5;
char is_prime[MAX_N];
int pn, prime[MAX_N];
int mu[MAX_N], smu[MAX_N];

void init_prime() {
    N = 300000;
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    mu[1] = 1;
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= pn && i * prime[j] <= N; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                mu[i * prime[j]] = 0;
                break;
            } else {
                mu[i * prime[j]] = -mu[i];
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        smu[i] = smu[i - 1] + mu[i];
    }
}

void calcul_length() {
    len = 2;
    for (int d = 1, dd; d <= N; d = dd + 1) {
        int m = N / d;
        i64 t = 0;
        for (int x = 1; m - A * x > 0; x ++) {
            t += (m - A * x) / B;
        }
        dd = N / m;
        // printf("d=%d,dd=%d, smu=%d\n", d, dd, smu[dd] - smu[d - 1]);
        len += (smu[dd] - smu[d - 1]) * t;
    }
}

int main() {
    srand(0x123f);
    init_prime();
    for (int J = 1; J <= 20; J ++) {
        int I = J <= 2 ? 1 : 
                J <= 7 ? 2 :
                J <= 12 ? 3 : 4;
        N = 300000;
        if (J == 1) N = 1;
        else if (I == 3) N = 5000;
        else if (J & 1) N -= (rand() << 15 | rand()) % (N / 5);

        if (I == 1) {
            do {
                A = (rand() << 15 | rand()) % N + 1;
                B = (rand() << 15 | rand()) % N + 1;
            } while (A + B <= N);
        } else {
            int n = 20;
            static set<int> ab;
            do {
                if (J & 2) {
                    for (A = 1; rand() % 2 == 0; A ++);
                    for (B = 1; rand() % 2 == 0; B ++);
                } else {
                    A = (rand() << 15 | rand()) % n + 1;
                    B = (rand() << 15 | rand()) % n + 1;
                }
            } while (ab.count(A << 16 | B));
            ab.insert(A << 16 | B);
        }

        calcul_length();
        printf("A=%d,B=%d,N=%d, len=%lld\n", A, B, N, len);
        if (I == 2) {
            L = 1;
            R = 300000;
            R -= (rand() << 15 | rand()) % (R / 5);
            R = min(R, len);
        } else if (len < 300000) {
            L = 1, R = len;
        } else {
            L = 0;
            for (int i = 1; i < 4; i ++) L = L << 15 | rand();
            L = L % (len - 300000) + 1;
            R = L + 300000 - 1;
        }

        static char fn[200];
        sprintf(fn, "data/%02d-%03d.in", I, J);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d\n", A, B, N);
        fprintf(f, "%lld %lld\n", L, R);
        fclose(f);
        
        sprintf(fn, "std.exe < data/%02d-%03d.in > data/%02d-%03d.out", I, J, I, J);
        system(fn);
    }
    return 0;
}