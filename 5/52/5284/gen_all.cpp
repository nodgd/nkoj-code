#include <bits/stdc++.h>

using namespace std;

int main() {
    FILE *f = fopen("1.in", "w");
    vector<pair<int,int>> ds;
    for (int n = 1; n <= 40; n ++) {
        for (int k = 1; k <= n; k ++) {
            ds.push_back(make_pair(n, k));
        }
    }
    int T = ds.size();
    reverse(ds.begin(), ds.end());
    fprintf(f, "%d\n", T);
    for (int i = 0; i < T; i ++) {
        fprintf(f, "%d %d\n", ds[i].first, ds[i].second);
    }
    fclose(f);
    return 0;
}