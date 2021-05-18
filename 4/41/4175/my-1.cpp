#include <bits/stdc++.h>

using namespace std;

int N;
int a[1000 + 5];

int main() {
    N = 1000;
    for (int i = 0; i <= N; i ++) {
        for (int j = i; j >= 1; j --) {
            a[j] = j & 1 ? a[j - 1] + a[j] : a[j - 1] - a[j];
        }
        a[i] = 1;
        for (int i = 1; )
    }


}