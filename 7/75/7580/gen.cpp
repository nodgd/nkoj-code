#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000000 + 5;

int N;
char s[MAX_N];

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        N = T <= 2 ? 200 :
            T <= 4 ? 2000 : 
            200000;
        for (int i = 1; i <= N; i ++) {
            s[i] = 'A' + rand() % 3;
            if (s[i - 1] == 'B' && rand() % 5) s[i] = 'C';
        }
        if (T <= 4 || T > 6) {
            int n = N / 4;
            n += 3 - n % 3;
            for (int i = 1; i <= n; i ++) {
                if (i * 3 <= n) s[i] = 'A';
                else if ((i - n / 3) % 2 == 1) s[i] = 'B';
                else s[i] = 'C';
            }

            int l = n + rand() % (N / 6);
            for (int i = 1; i <= n; i ++) {
                s[l + i] = 'A' + i % 3;
            }
        }
        string fn = "data/data" + to_string(T) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        fprintf(f, "%s\n", s + 1);
        fclose(f);
    }
    return 0;
}