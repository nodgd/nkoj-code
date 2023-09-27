#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10782);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int Q, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    fprintf(f, "%d\n", Q);
    int N = 1;
    int Z = Ty == "zhua1" ? 40 :
            Ty == "zhua2" ? 50 :
            Ty == "zhua3" ? 60 :
            Ty == "zhua4" ? 80 : 0;
    vector<int> La;
    La.push_back(1);
    for (int i = 1, la = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1, x;
        if (Ty == "lot2") {
            op = Rand() % 10 < 9 ? 2 : 1;
        } else if (Z) {
            op = Rand( )% 10 < 9 ? 1 : 2;
        }

        if (op == 1) {
            if (Ty == "rand1") {
                x = Rand() % N + 1;
            } else if (Ty == "rand2") {
                x = N - Rand() % (1 + (int)log2(N));
                x = min(max(x, 1), N);
            } else if (Ty == "bin") {
                x = (N + 1) >> 1;
            } else if (Ty == "mix1") {
                if (N < 200) x = N;
                else if (i <= Q * 0.3) x = ceil(sqrt(Rand() % 40000 + 1));
                else if (i <= Q * 0.6) x = Rand() % 200 + 1;
                else x = Rand() % N + 1;
            } else if (Ty == "mix2") {
                if (Rand() % (Q / 200) == 0) x = La.back(), La.push_back(N + 1);
                else x = Rand() % (N - La.back() + 1) + La.back();
            } else if (Ty == "lot2") {
                x = Rand() % N + 1;
                x = max(x, (int)(Rand() % N + 1));
                x = max(x, (int)(Rand() % N + 1));
            } else {
                x = N % Z == 1 ? 1 : N;
                if (Rand() % 500 == 0) x = Rand() % N + 1;
            }
        } else {
            x = Rand() % N + 1;
            for (int j = 1; i > Q * 0.2 && j <= 4; j ++) {
                x = min(x, (int)(Rand() % N + 1));
            }
            if (Ty == "rand2") {
                x = N - Rand() % 1000, x = max(x, 1);
            } if (Ty == "mix1") {
                if (Rand() % 3) x =  min(N, (int)(Rand() % 200 + 1));
            } else if (Ty == "mix2") {
                if (Rand() % 3) x = La[Rand() % La.size()];
            } else if (Ty == "lot2") {
                x = Rand() % N + 1;
            } else if (Z) {
                x = Rand() % N + 1;
                if (Rand() % 10 == 0) x = 1;
            }
        }

        assert(1 <= x && x <= N);
        fprintf(f, "%d %d\n", op, x);
        N += op == 1;
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5e5, "rand1");
    gen_one(5e5, "rand2");
    gen_one(5e5, "bin");
    gen_one(5e5, "mix1");
    gen_one(5e5, "mix2");

    gen_one(5e5, "lot2");
    gen_one(5e5, "zhua1");
    gen_one(5e5, "zhua2");
    gen_one(5e5, "zhua3");
    gen_one(5e5, "zhua4");
}