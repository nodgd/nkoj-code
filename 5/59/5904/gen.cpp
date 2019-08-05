#include <cstdio>
#include <cstdlib>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    int T = 20;
    int n[20];
    for (int i = 0; i < T; i ++)  {
        bool flag = false;
        do {
            n[i] = rand() % 59 + 2;
            flag = false;
            for (int j = 0; j < i; j ++) {
                if (n[i] == n[j]) {
                    flag = true;
                }
            }
        } while (flag);
    }
    sort(n, n + T);
    for (int i = 0; i < T; i ++) {
        printf("%d%c", n[i], i + 1 < T ? ' ' : '\n');
    }
    for (int i = 0; i < T; i ++) {
        string fn = "data/data" + to_string(i) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        fprintf(f, "%d\n", n[i]);
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(i) + ".in > data/data" + to_string(i) + ".ans";
        system(fn.c_str());
    }
    return 0;
}