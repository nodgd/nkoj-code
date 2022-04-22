#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;

int T, N;
char ss[150];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        set<string> a, b;
        int ok = 1;
        for (int i = 1; i <= N; i ++) {
            scanf("%s", ss);
            string s = ss;
            a.insert(s);
            if (b.count(s)) ok = 0;
            b.insert(s);
            while (s.size() > 1) {
                s.pop_back();
                if (a.count(s)) ok = 0;
                b.insert(s);
            }
        }
        printf(ok ? "YES\n" : "NO\n");
    }
    return 0;
}