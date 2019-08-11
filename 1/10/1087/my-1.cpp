#include <cstdio>
#include <queue>

using namespace std;

int main() {
    const int MAX_N = 1000 + 5;
    const int MAX_M = 2000 + 5;
    int N, M;
    static char a[MAX_N][MAX_M];
    scanf("%d%d\n", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%[^\n]\n", a[i]);
    }
    auto find = [&] (char ch) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < M; j ++) {
                if (a[i][j << 1] == ch) {
                    return make_pair(i, j);
                }
            }
        }
    };
    int ans = [&] () {
        queue<pair<pair<int, int>, int>> que;
        que.push(make_pair(find('1'), 0));
        while (!que.empty()) {
            auto p = que.front();
            que.pop();
            static int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
            for (int d = 0; d < 4; d ++) {
                auto q = make_pair(make_pair(p.first.first + dx[d], p.first.second + dy[d]), p.second + 1);
                if (q.first.first >= 0 && q.first.first < N && q.first.second >= 0 && q.first.second < M) {
                    if (a[q.first.first][q.first.second << 1] == '3') {
                        return q.second;
                    } else if (a[q.first.first][q.first.second << 1] == '0') {
                        a[q.first.first][q.first.second << 1] = '2';
                        que.push(q);
                    }
                }
            }
        }
        return -1;
    } ();

    printf("%d\n", ans);
    return 0;
}