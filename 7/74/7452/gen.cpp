#include <bits/stdc++.h>

using namespace std;

int n[] = {
    13, 33, 57, 68, 72,
    123, 163, 210, 235, 255,
    312, 340, 370, 410, 425,
    444, 455, 479, 499, 500
};

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = 20;
    for (int i = 0; i < T; i ++) {
        string fn = "data/data" + to_string(i) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        fprintf(f, "%d\n", n[i]);
        fclose(f);

        fn = "my-1.exe < " + fn + " > data/data" + to_string(i) + ".out";
        system(fn.c_str());
    }
    return 0;
}