#include <cstdio>
#include <map>

using namespace std;

int main() {
    int N, M, x;
    map<int, int> box;
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &x);
        box[x] = i;
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &x);
        if (x > box.begin()->first) {
            box[x] = i + N;
            printf("%d ", box.begin()->second);
            box.erase(box.begin());
        }
    }
    printf("\n");
    return 0;
}