#include <bits/stdc++.h>

using namespace std;

int N;
char a[100], b[100];

int main() {
    scanf("%d", &N);
    multiset<string> s;
    for (int i = 1; i <= N; i ++) {
        scanf("%s%s", a, b);
        if (a[0] == 'A') {
            s.insert(string(b));
        } else if (a[0] == 'B') {
            auto it = s.find(string(b));
            if (it != s.end()) s.erase(it);
        } else {
            int k = s.find(string(b)) != s.end();
            printf(k ? "yes\n" : "no\n");
        }
    }
    return 0;
}