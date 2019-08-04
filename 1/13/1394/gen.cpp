#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main() {
    int T = 20;
    int n[] = {
        1, 2, 9, 10, 13,
        20, 25, 70, 95, 100,
        108, 907, 3020, 5400, 9070503,
        99999996, 100000000, 707070707, 999999939, 1000000000,
    };

    for (int i = 0; i < T; i ++) {
        string t = "data/data" + to_string(i) + ".in";
        freopen(t.c_str(), "w", stdout);
        printf("%d\n", n[i]);
        fclose(stdout);

        t = "my-1.exe < data/data" + to_string(i) + ".in > data/data" + to_string(i) + ".ans";
        system(t.c_str());
    }
    return 0;
}