#include <cstdio>

using namespace std;

const int MAX_BUFFER = 20 << 20;
char write_buffer[MAX_BUFFER];
char *write_ptr = write_buffer;

inline void write_char(char c) {
    *write_ptr ++ = c;
}

inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
        return;
    }
    if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char o[35];
    int i;
    for (i = 0; x; i ++, x /= 10) {
        o[i] = x % 10 + '0';
    }
    for (i --; i >= 0; i --) {
        write_char(o[i]);
    }
}

inline void print(int x, int y, int d) {
    write_int(x);
    write_char(' ');
    write_int(y);
    write_char(' ');
    write_int(d);
    write_char('\n');
}

struct pii {
    int x, y;
};
int dx[] = {0, 0, 1, 1}, dy[] = {0, 1, 0, 1};

void solve(int k, int x, int y, pii p) {
    int m = 1 << k - 1;
    int d = (p.x >= x + m) * 2 + (p.y >= y + m);
    print(x + m - (d >> 1), y + m - (d & 1), d + 1);
    for (int i = 0; k > 1 && i < 4; i ++) {
        solve(k - 1, x + dx[i] * m, y + dy[i] * m, d == i ? p : (pii){x + m - 1 + dx[i], y + m - 1 + dy[i]});
    }
}

int main() {
    int k, x, y;
    scanf("%d%d%d", &k, &x, &y);
    solve(k, 1, 1, (pii){x, y});
    fwrite(write_buffer, 1, write_ptr - write_buffer, stdout);
    return 0;
}