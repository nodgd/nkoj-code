#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int N_[] = {0,
        2, 3, 4, 5, 6, 7, 9, 10, 15, 18,
        55, 66, 97, 100, 
        888, 973, 15625, 16384,
        456789, 987654,
    };
    for (int T = 1; T <= 20; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        freopen(fn.c_str(), "w", stdout);
        printf("%d\n", N_[T]);
        fclose(stdout);
    }
    return 0;
}