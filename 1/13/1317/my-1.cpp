#include <stdio.h>

const int MAX_BUFFER_SIZE = 8 << 20;
const int MAX_N = 50000 + 8;

int sa[MAX_N];
int sb[MAX_N];

char readBuffer[MAX_BUFFER_SIZE];
char * readPtr = readBuffer;

inline void readInt(int & x) {
    while (* readPtr < '0' || * readPtr > '9') {
        readPtr ++;
    }
    for (x = 0; '0' <= * readPtr && * readPtr <= '9'; readPtr ++) {
        x = x * 10 + (* readPtr - '0');
    }
}

int main() {
    fread(readBuffer, 1, MAX_BUFFER_SIZE, stdin);
    int N, M;
    readInt(N);
    readInt(M);
    for (int i = 1; i <= M; i ++) {
        int k, l, r;
        readInt(k);
        readInt(l);
        readInt(r);
        if (k == 1) {
            for (int j = l; j <= N; j += j & - j) {
                sa[j] += 1;
            }
            for (int j = r; j <= N; j += j & - j) {
                sb[j] += 1;
            }
        } else {
            int ans = 0;
            for (int j = r; j >= 1; j -= j & - j) {
                ans += sa[j];
            }
            for (int j = l - 1; j >= 1; j -= j & - j) {
                ans -= sb[j];
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}