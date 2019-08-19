#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <functional>

using namespace std;

struct Node {//BFS队列的一个元素，包含坐标和步数
    int x, y, step;
    Node(int x_, int y_, int step_) {
        x = x_;
        y = y_;
        step = step_;
    }
};
int bfs(int x0, int y0) {//BFS的起点坐标
    queue<Node> q;
    q.push(Node(x0, y0, 0));//将起点假如队列中
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    while (!q.empty()) {
        Node a = q.front();//获取并删除队首元素
        q.pop();
        for (int i = 0; i < 4; i ++) {
            Node b(a.x + dx[i], a.y + dy[i], a.step + 1);//考虑向dx[i], dy[i]方向走一步
            if (1 <= b.x && b.x <= N && 1 <= b.y && b.y <= M) {//不能超出地图范围
                if (m[b.x][b.y] == 3) {//如果遇到目的地，返回结果
                    return b.step;
                } else if (m[b.x][b.y] == 0) {//如果遇到空地，加入队列并标记为障碍
                    m[b.x][b.y] = 2;
                    q.push(b);
                }
            }
        }
    }
    return -1;//如果找不到目的地（这道题不会发生这种情况），返回无解
}

int main() {
    typedef char i8;
    typedef unsigned char u8;
    typedef short i16;
    typedef unsigned short u16;
    typedef int i32;
    typedef unsigned int u32;
    typedef long long i64;
    typedef unsigned long long u64;
    #ifdef __int128_t
        typedef __int128_t i128;
        typedef __uint128_t u128;
    #endif

    static char _R_read_buf[1 << 20];
    char* _R_read_ptr = _R_read_buf;
    char* _R_read_end = _R_read_buf;
    bool _R_read_eof = false;
    auto read_char = [&] () {
        if (_R_read_eof) {
            return '\0';
        }
        if (_R_read_ptr == _R_read_end) {
            _R_read_end = _R_read_buf + fread(_R_read_buf, 1, 1 << 20, stdin);
            _R_read_ptr = _R_read_buf;
        }
        if (_R_read_end == _R_read_buf) {
            _R_read_eof = true;
            return '\0';
        }
        return *_R_read_ptr ++;
    };
    auto read_eof = [&] () {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ') {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    auto read_visible_char = [&] () {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    auto read_string = [&] (char* s) {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ') {
            *s++ = ch;
            ch = read_char();
        }
        *s = 0;
    };
    auto read_int = [&] () {
        int x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };
    auto read_int64 = [&] () {
        i64 x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0ll;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };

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





    return 0;
}