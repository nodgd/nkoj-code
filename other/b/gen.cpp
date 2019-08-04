#include <cstdio>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));
    int T = 10;
    int n[10] = {};
    int m[10] = {  1,  2,  2,  3,  3,  3,  4,  4,  4,  4};
    for (int i = 0; i < T; i ++)  {
        if (m[i] == 2 || m[i] == 3) {
            n[i] = (rand() << 15 | rand()) % 1000000 + 1;
        } else {
            n[i] = (rand() << 15 | rand()) % 1000000000 + 1;
        }
    }
    for (int i = 0; i < T; i ++) {
        printf("%d %d\n", n[i], m[i]);
    }
    for (int i = 0; i < T; i ++) {
        string fn = "data/data" + to_string(i) + ".in";
        FILE* f = fopen(fn.c_str(), "w");
        fprintf(f, "%d %d\n", n[i], m[i]);
        fclose(f);

        fn = "my-1.exe < data/data" + to_string(i) + ".in > data/data" + to_string(i) + ".ans";
        system(fn.c_str());
    }
    return 0;
}