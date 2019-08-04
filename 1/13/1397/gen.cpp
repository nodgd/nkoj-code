#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main() {
    int T = 20;
    int h[] = {
        0, 0, 0, 0, 0,
        1, 2, 3, 4, 5,
        10, 11, 12, 13, 14, 15,
        20, 20, 20, 20, 20,
    };
    int k[] = {
        0, 5, 10, 15, 20,
        18, 15, 12, 9, 6,
        15, 16, 17, 18, 19,
        0, 2, 16, 18, 20,
    };

    for (int i = 0; i < T; i ++) {
        string t = "data/data" + to_string(i) + ".in";
        freopen(t.c_str(), "w", stdout);
        printf("%d %d\n", h[i], k[i]);
        fclose(stdout);

        t = "my-1.exe < data/data" + to_string(i) + ".in > data/data" + to_string(i) + ".ans";
        system(t.c_str());
    }
    return 0;
}