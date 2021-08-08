#include <bits/stdc++.h>
#include "testlib.h"

using namespace std;

const int MAX_A = 1000000 + 5;
char is_prime[MAX_A];

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    string gr = validator.group();
    int g = 0;
    if (gr.substr(0, 8) == "testcase") g = atoi(gr.substr(8).c_str());
    else ensuref(gr == "sample", "group error");
    const int n_limit_[] = {2000, 1, 1, 2, 100, 100, 100, 800, 1200, 1500, 2000};
    int n_limit = n_limit_[g];
    int a_limit = g == 1 ? 1000 : 1000000;
    if (g == 5) {
        for (int i = 2; i <= a_limit; i ++) is_prime[i] = 1;
        for (int i = 2; i <= a_limit; i ++) {
            if (is_prime[i]) {
                for (int j = i + i; j <= a_limit; j += i) {
                    is_prime[j] = 0;
                }
            }
        }
    }

    int N = inf.readInt(1, n_limit, "n");
    inf.readEoln();
    for (int i = 1; i <= N; i ++) {
        int a = inf.readInt(1, a_limit, "a[i]");
        if (g == 4) ensuref(!(a & a - 1), "a[i] should be 2^k");
        if (g == 5) ensuref(is_prime[a], "a[i] should be prime");
        if (i < N) inf.readSpace();
    }
    inf.readEoln();
    inf.readEof();
    return 0;
}