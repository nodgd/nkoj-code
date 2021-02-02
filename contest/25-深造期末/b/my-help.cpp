#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 20;

int sg[MAX_N], vis[MAX_N], vis_;

int main() {
    sg[0] = 0;
    for (int i = 1; i <= 1000; i ++) {
        vis_ ++;
        for (int j = 0; j < i; j ++) if ((i ^ j) <= i) vis[sg[j]] = vis_;
        for (sg[i] = 0; vis[sg[i]] == vis_; sg[i] ++);
        printf("sg[%d]=%d\n", i, sg[i]);
    }
    return 0;
}