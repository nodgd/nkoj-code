#include <bits/stdc++.h>

using namespace std;

int main(int argc, char** argv) {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    assert(argc == 2);
    int T, N, MX = 1000000000;
    static int x[MAX_N], y[MAX_N];
    sscanf(argv[1], "%d", &T);
    if (T == 1) N = 4;
    else if (T == 2) N = 50;
    else if (T == 3) N = 200;
    else if (T <= 5) N = 2000;
    else N = 50000;
    for (int i = 1; i <= N; i ++) {
        
    }


    
}