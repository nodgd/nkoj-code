#include <cstdio>
#include <set>

using namespace std;

int main() {
    int N, M, op, x;
    set<int> S;
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &x);
        S.insert(x);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d", &op, &x);
        printf(S.find(x) != S.end() ? "yes\n" : "no\n");
        if (op == 1) {
            S.erase(x);
        } else {
            S.insert(x);
        }
    }
    for (; !S.empty(); S.erase(S.begin())) {
        printf("%d%c", *S.begin(), S.size() > 1 ? ' ' : '\n');
    }
    return 0;
}