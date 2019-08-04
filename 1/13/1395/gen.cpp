#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main() {
    int T = 20;
    int n[] = {
        1, 2, 1, 2, 2, 3, 4, 2, 2, 4,
        10, 20, 30, 80, 100, 100, 100, 100,  100,   100,
    };
    int k[] = {
        0, 0, 1, 1, 2, 2, 3, 4, 5, 25,
        16, 16, 32, 32,  32,  10,  90, 198, 9753, 19801,
    };

    for (int i = 0; i < T; i ++) {
        string t = "data/data" + to_string(i) + ".in";
        freopen(t.c_str(), "w", stdout);
        printf("%d %d\n", n[i], k[i]);
        fclose(stdout);

        t = "my-1.exe < data/data" + to_string(i) + ".in > data/data" + to_string(i) + ".ans";
        system(t.c_str());
    }
    return 0;
}