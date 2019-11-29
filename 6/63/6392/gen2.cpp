#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10 + 5;

static int dx_[] = {0, 1, 1, 1, 1, 2};
static int dy_[] = {0, 0, 1, 2, 3, 0};
static char F[] = "ULFRBD";

int N;
char mp[MAX_N * 3][MAX_N * 4];
char mpt[][MAX_N][MAX_N] = {
    {//0
        "1111111111",//1
        "0000000001",//2
        "1111111111",//3
        "1000000000",//4
        "1111111111",//5
        "0000000001",//6
        "1111111111",//7
        "1000000000",//8
        "1011101110",//9
        "1110111011",//10
    }, {//1
        "0100000000",//1
        "0101110111",//2
        "0101010101",//3
        "0111011101",//4
        "0000000001",//5
        "0111011101",//6
        "0101010101",//7
        "0101110111",//8
        "0100000000",//9
        "0111111111",//10
    }, {//2
        "0101010101",//1
        "0111011101",//2
        "1101010101",//3
        "0101110111",//4
        "1101000100",//5
        "1011011111",//6
        "1100110010",//7
        "0110011011",//8
        "1100110001",//9
        "0011001010",//10
    }, {//3
        "1001000000",//1
        "0110110010",//2
        "0001100110",//3
        "0010000010",//4
        "1100101001",//5
        "0010001110",//6
        "0001110010",//7
        "0110000010",//8
        "0011111010",//9
        "1100000000",//10
    }
};

void gen_face(int dx, int dy) {
    static int a[MAX_N][MAX_N], b[MAX_N][MAX_N];
    int k = rand() % 4;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            a[x][y] = mpt[k][x - 1][y - 1];
        }
    }
    k = rand() % 4;
    while (k --) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                b[x][y] = a[y][N + 1 - x];
            }
        }
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                a[x][y] = b[x][y];
            }
        }
    }
    if (rand() & 1) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                b[x][y] = a[x][N + 1 - y];
            }
        }
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                a[x][y] = b[x][y];
            }
        }
    }
    k = rand() % 3 == 0;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            if (rand() % 10 == 0) {
                a[x][y] ^= 1;
            }
            if (k) {
                a[x][y] = '0' + rand() % 2;
            }
            mp[x + dx][y + dy] = a[x][y];
            // mp[x + dx][y + dy] = '1';
        }
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    N = 5;
    int M = rand() % 1000;
    M = 20;
    int Q = 100000;
    Q = 200;
    printf("%d\n", N);
    for (int f = 0; f < 6; f ++) {
        int dx = dx_[f] * N;
        int dy = dy_[f] * N;
        gen_face(dx, dy);
    }
    for (int i = 1; i <= N * 3; i ++) {
        printf("%s\n", mp[i] + 1);
    }
    printf("%d\n", M);
    int f0 = rand() % 6;
    for (int i = 1; i <= M; i ++) {
        int f1, f2, x1, y1, x2, y2, dx, dy;
        do {
            f1 = rand() % 6;
            x1 = rand() % N + 1;
            y1 = rand() % N + 1;
            dx = dx_[f1] * N;
            dy = dy_[f1] * N;
        } while (f1 == f0 || mp[x1 + dx][y1 + dy] == '0');
        do {
            f2 = rand() % 6;
            x2 = rand() % N + 1;
            y2 = rand() % N + 1;
            dx = dx_[f2] * N;
            dy = dy_[f2] * N;
        } while (f1 == f0 || mp[x2 + dx][y2 + dy] == '0');
        printf("%c %d %d %c %d %d\n", 
            F[f1], x1, y1,
            F[f2], x2, y2
        );
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int f1, f2, x1, y1, x2, y2, dx, dy;
        do {
            f1 = rand() % 6;
            x1 = rand() % N + 1;
            y1 = rand() % N + 1;
            dx = dx_[f1] * N;
            dy = dy_[f1] * N;
        } while (mp[x1 + dx][y1 + dy] == '0');
        do {
            f2 = rand() % 6;
            x2 = rand() % N + 1;
            y2 = rand() % N + 1;
            dx = dx_[f2] * N;
            dy = dy_[f2] * N;
        } while (mp[x2 + dx][y2 + dy] == '0');
        printf("%c %d %d %c %d %d\n", 
            F[f1], x1, y1,
            F[f2], x2, y2
        );
    }
    return 0;
}