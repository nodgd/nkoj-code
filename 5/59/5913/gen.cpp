#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

int a[2000 + 5];

int main(int argc, char** argv) {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    int N_[] = {
        3, 4, 15, 20,
        100, 130, 160, 180, 190, 200,
        1000, 1234, 1539, 1722, 1899,
        1976, 1989, 1997, 2000, 2000,
    };

    int T;
    sscanf(argv[1], "%d", &T);
    int N = N_[T];
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    if (N > 200) {
        auto cmp = [] (int x, int y) {
            return x > y;
        };
        for (int i = 1; i <= 5; i ++) {
            int l, r;
            do {
                l = rand() % N + 1;
                r = rand() % N + 1;
                if (l > r) {
                    swap(l, r);
                }
            } while (r - l + 1 >= N / 10);
            if (rand() & 1) {
                sort(a + l, a + 1 + r, cmp);
            } else {
                sort(a + l, a + 1 + r);
            }
        }
    }
    static char buf[100];
    sprintf(buf, "data/data%d.in", T);
    FILE* f = fopen(buf, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(buf, "my-1.exe < data/data%d.in > data/data%d.ans", T, T);
    system(buf);
    return 0;
}