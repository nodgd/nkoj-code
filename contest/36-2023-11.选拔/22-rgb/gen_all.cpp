#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x360022);
int pid;
char fn[1000], fm[1000];


void gen_one(int N, int M, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    sprintf(fm, "my-1.exe < data/%d.in > my-1.out 2> my-1.log", pid);
    if (pid > 100) {
        sprintf(fn, "data/rgb%d.in", pid);
        sprintf(fm, "my-1.exe < data/rgb%d.in > my-1.out 2> my-1.log", pid);
    }

    int V = 1e9;
    static set<int> S;
    for (int tid = 1; tid <= 10; tid ++) {
        printf("pid=%d, tid=%d\n", pid, tid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            int x, y, r, g, b;
            if (i < N) {
                x = i;
                y = i - 1 - Rand() % 10;
                y = max(y, 1);
            } else {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } while (x == y);
            }
            r = Rand() % (V + 1);
            g = Rand() % (V + 1);
            b = Rand() % (V + 1);
            if (Ty == "<<") {
                if (r > g) swap(r, g);
                if (g > b) swap(g, b);
                if (r > g) swap(r, g);
            } else if (Ty == "g=r") {
                g = r;
            }
            fprintf(f, "%d %d %d %d %d\n", x, y, r, g, b);
        }
        fclose(f);
        system(fm);


        f = fopen("my-1.log", "r");
        int t = 0, c = 0;
        fscanf(f, "ans_rgb=%d\n", &t);
        fscanf(f, "clock=%d\n", &c);
        fclose(f);
        if (pid <= 3 || pid >= 10) {
            printf("pid=%d, t=%d, clock=%d\n", pid, t, c);
            break;
        } 
        if (!S.count(t)) {
            S.insert(t);
            printf("pid=%d, t=%d, clock=%d\n", pid, t, c);
            break;
        }
    }
    sprintf(fm, "cp my-1.out data/%d.out", pid);
    if (pid > 100) {
        sprintf(fm, "cp my-1.out data/rgb%d.ans", pid);
    }
    system(fm);
}

int main() {
    gen_one(8, 12, "");
    gen_one(15, 20, "");
    gen_one(3e4, 1e5, "<<");
    gen_one(1e5, 3e5, "<<");
    gen_one(3e4, 1e5, "g=r");
    gen_one(1e5, 3e5, "g=r");
    gen_one(3e4, 1e5, "");
    gen_one(5e4, 2e5, "");
    gen_one(8e4, 2.4e5, "");
    gen_one(1e5, 3e5, "");

    pid = 101;
    gen_one(15, 20, "");
    gen_one(1e5, 3e5, "<<");
    gen_one(1e5, 3e5, "g=r");
    gen_one(1e5, 3e5, "");
}