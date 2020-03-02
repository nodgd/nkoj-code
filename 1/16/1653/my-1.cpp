#include <bits/stdc++.h>

using namespace std;

const int MAX_LEN = 20000 + 5;

struct BigInt {
    int len, v[MAX_LEN];
    void read() {
        static char buf[MAX_LEN];
        scanf("%s", buf);
        len = strlen(buf);
        for (int i = 0; i < len; i ++) {
            v[i] = buf[len - 1 - i] - '0';
        }
    }
    bool operator < (const BigInt &b) const {
        if (len != b.len) {
            return len < b.len;
        }
        for (int i = len - 1; i >= 0; i --) {
            if (v[i] != b.v[i]) {
                return v[i] < b.v[i];
            }
        }
        return false;
    }
    void print() {
        printf("<len=%d,", len);
        for (int i = len - 1; i >= 0; i --) {
            printf("%d", v[i]);
        }
        printf(">");
    }
} a, b, c;

bool check(int x) {
    long long ov = 0;
    for (int &i = c.len = 0; i < b.len || ov; i ++) {
        ov += 1ll * b.v[i] * x;
        c.v[i] = ov % 10;
        ov /= 10;
    }
    return !(a < c);
}

int main() {
    a.read();
    b.read();
    int l = 0, r = 2000000000;
    while (l < r) {
        int mid = l + (r - l + 1 >> 1);
        if (check(mid)) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    printf("%d\n", l);
    return 0;
}