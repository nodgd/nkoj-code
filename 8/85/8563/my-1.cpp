#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;

int N;
string a[MAX_N];

bool cmp(const string &a, const string &b) {
    return a + b > b + a;
}

int main() {
    ios::sync_with_stdio(false);
    cin >> N;
    for (int i = 1; i <= N; i ++) {
        cin >> a[i];
    }
    sort(a + 1, a + 1 + N, cmp);
    for (int i = 1; i <= N; i ++) {
        printf("%s", a[i].c_str());
    }
    printf("\n");
    return 0;
}