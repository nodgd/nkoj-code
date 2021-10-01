#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    set<int> s;
    for (int i = 1; i <= 20; i ++) {
        int n;
        do {
            n = (rand() << 15 | rand()) % 1001;
        } while (s.count(n));
        FILE *f = fopen((to_string(i) + ".in").c_str(), "w");
        fprintf(f, "%d\n", n);
        fclose(f);

        system(("my-1.exe < " + to_string(i) + ".in > " + to_string(i) + ".out").c_str());
    }
    return 0;
}