#include <cstdio>
#include <random>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 2000000 + 5;
mt19937 Rand(0x0);

i64 Lim;
int N, x[MAX_N][3];

void gen_sub_1() {
    printf("2 0\n");
    printf("1 1 1\n");
    printf("2 2 2\n");
}
void gen_sub_2345(int N_, i64 Lim_) {
    N = N_, Lim = Lim_;
    write_int(N), write_char(' ');
    write_int(Lim), write_char('\n');
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        int z = Rand() % N + 1;
        write_int(x), write_char(' ');
        write_int(y), write_char(' ');
        write_int(z), write_char('\n');
    }
    write_flush();
}

int main() {
    int sid = 0x1;
    if (sid == 1) {
        gen_sub_1();
    } else if (sid == 2) {
        gen_sub_2345(11, 110);
    } else if (sid == 3) {
        gen_sub_2345(20, 330);
    } else if (sid == 4) {
        gen_sub_2345(1000, 260000);
    } else {
        gen_sub_2345(1e6, 30000000000ll);
    }
    return 0;
}