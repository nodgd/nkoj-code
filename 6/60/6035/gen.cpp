#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    for (int t = 0; t < 10; t ++) {
        int C = t < 4 ? 100 : 1000000000;
        int T = t < 4 ? 10 : 50;
        string fn = "data/data" + to_string(t) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        fprintf(f, "%d\n", T);
        set<int> K;
        for (int i = 1; i <= T; i ++) {
            int k, c = 0;
            while (rand() >> 5 & 3) {
                c ++;
            }
            c = c > 5 ? 5 : c;
            if (C == 100) {
                c = rand() % 3;
            }
            for (int j = 1; ; j ++) {
                k = (rand() << 15 | rand()) % C + 1;
                int cc = 0;
                cc += k % 5 == 0;
                cc += k % 7 == 0;
                cc += k % 11 == 0;
                cc += k % 19 == 0;
                cc += k % 29 == 0;
                if (cc >= c && K.find(k) == K.end()) {
                    break;
                }
                if (j % 1000000 == 0) {
                    c --;
                }
            }
            fprintf(f, "%d\n", k);
            K.insert(k);
        }
        fclose(f);
        fn = "my-1.exe < data/data" + to_string(t) + ".in > data/data" + to_string(t) + ".ans";
        system(fn.c_str());
    }
    return 0;
}