#include <bits/stdc++.h>

using namespace std;

int main() {
    for (int T = 1; T <= 10; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        freopen(fn.c_str(), "w", stdout);
        printf("%d\n", T);
        fclose(stdout);

        fn = "my-1.exe < data/data" + to_string(T) + ".in > data/data" + to_string(T) + ".out";
        system(fn.c_str());
    }
    return 0;
}