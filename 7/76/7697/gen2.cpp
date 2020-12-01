#include <bits/stdc++.h>

using namespace std;

int X, Y, P;
pair<int,int> p[1 << 20];

int main() {
    srand(time(0));
    X = 30000;
    Y = 1000000000;

    int N = 2000;
    string fn = "datax.in";
    FILE *f = fopen(fn.c_str(), "wb");
    fprintf(f, "%d\n", N);

    set<pair<int,int>> ps;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        do {
            x = (rand() << 30 ^ rand() << 15 ^ rand()) % (X + 1);
            y = (rand() << 30 ^ rand() << 15 ^ rand()) % (Y + 1);
        } while (ps.count(make_pair(x, y)));
        fprintf(f, "%d %d\n", x, y);
        ps.insert(make_pair(x, y));
    }
    fclose(f);
    ps.clear();
    return 0;
}