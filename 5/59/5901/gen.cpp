#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main() {
    int T = 20;
    int n[] = {
        1, 2, 3, 5, 7,
        12, 23, 34, 45, 56,
        123, 234, 345, 456, 567,
        1234, 2345, 3456, 4567, 5000,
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