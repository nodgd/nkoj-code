#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main() {
    int T = 20;
    int n[] = {
        1, 2, 3, 5, 7,
        12, 56, 123, 765, 1234,
        3456, 9876, 13579, 24680, 33333,
        55555, 77777, 98765, 99923, 100000
    };

    for (int i = 0; i < T; i ++) {
        string t = "data/data" + to_string(i) + ".in";
        freopen(t.c_str(), "w", stdout);
        printf("%d\n", n[i]);
        fclose(stdout);

        t = "my-2.exe < data/data" + to_string(i) + ".in > data/data" + to_string(i) + ".ans";
        system(t.c_str());
    }
    return 0;
}