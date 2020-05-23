#include <bits/stdc++.h>

using namespace std;

int bfs(string st, string en) {
    map<string, int> vis;
    queue<string> q;
    q.push(st);
    vis[st] = 0;
    while (q.size()) {
        string a = q.front();
        q.pop();
        for (int i = 0; i < 4; i ++) {
            string b = a;
            //第i位 加1
            b[i] = b[i] == '9' ? '1' : b[i] + 1;
            if (vis.count(b) == 0) {
                vis[b] = vis[a] + 1;
                if (b == en) {
                    return vis[b];
                }
                q.push(b);
            }
        }
        for (int i = 0; i < 4; i ++) {
            string b = a;
            //第i位 减1
            b[i] = b[i] == '1' ? '9' : b[i] - 1;
            if (vis.count(b) == 0) {
                vis[b] = vis[a] + 1;
                if (b == en) {
                    return vis[b];
                }
                q.push(b);
            }
        }
        for (int i = 0; i < 3; i ++) {
            string b = a;
            //交换i, i+1两位
            swap(b[i], b[i + 1]);
            if (vis.count(b) == 0) {
                vis[b] = vis[a] + 1;
                if (b == en) {
                    return vis[b];
                }
                q.push(b);
            }
        }
    }
    return -1;
}

int main() {
    string a, b;
    for (int i = 1, x; i <= 4; i ++) {
        cin >> x;
        a += '0' + x;
    }
    for (int i = 1, x; i <= 4; i ++) {
        cin >> x;
        b += '0' + x;
    }
    cout << bfs(a, b);
    return 0;
}