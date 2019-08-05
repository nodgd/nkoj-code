#include <cstdio>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));
    int T = 20;
    int n[20] = {
        1, 2, 5, 7, 9, 
        10, 27, 63, 99, 136,
        172, 181, 194, 200, 479,
        899, 2048, 2800, 4396, 4999,
    };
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