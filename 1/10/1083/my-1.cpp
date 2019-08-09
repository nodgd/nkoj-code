#include <cstdio>
#include <string>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

const int MAX_N = 200 + 5;
const int P = 100000007;

int n, N;
int hf[MAX_N][MAX_N][3];

struct Node {
    int key;
    int s_h;
    string s;
    int pos;
    Node* next;

    Node() {
        key = 0;
        s_h = 0;
        s = "";
        pos = 0;
        next = NULL;
    }
};

struct NodePtr {
    Node* p;
    NodePtr(Node* p_) : p(p_) {
    }
};

bool operator < (const NodePtr &a, const NodePtr &b) {
    if (a.p->key != b.p->key) {
        return a.p->key < b.p->key;
    } else if (a.p->s_h != b.p->s_h) {
        return a.p->s_h < b.p->s_h;
    } else {
        return a.p->s < b.p->s;
    }
}

bool cmp_eq(const Node* const a, const Node* const b) {
    if (a == NULL || b == NULL)  {
        return a == b;
    } else if (a->s_h != b->s_h) {
        return false;
    } else {
        return a->s == b->s;
    }
}

void init_hash() {
    hf[0][0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= n && j <= i; j ++) {
            for (int k = 0; k <= 2; k ++) {
                if (i - j - k > n) {
                    continue;
                }
                int t = 0;
                t += j >= 1 ? hf[i - 1][j - 1][k] : 0;
                t += k >= 1 ? hf[i - 1][j][k - 1] : 0;
                t += i - j - k >= 1 ? hf[i - 1][j][k] : 0;
                hf[i][j][k] = t;
            }
        }
    }
}

int get_hash(const string &s) {
    int c0 = 2, c1 = n, res = 0;
    for (int i = 0; i < N; i ++) {
        if (s[i] == '_') {
            c0 --;
        } else if (s[i] == 'O') {
            res += c0 > 0 ? hf[N - i - 1][c1][c0 - 1] : 0;
            c1 --;
        } else {
            res += c0 > 0 ? hf[N - i - 1][c1][c0 - 1] : 0;
            res += c1 > 0 ? hf[N - i - 1][c1 - 1][c0] : 0;
        }
    }
    return res;
}

int get_key(const string &a, const string &b) {
    int res = 0;
    for (int i = 0; i < a.length(); i ++) {
        res += a[i] != b[i];
    }
    return res;
}

void bfs(const string &st, const string &en) {
    int st_h = get_hash(st);
    int en_h = get_hash(en);
        
    Node* p = new Node();
    p->key = get_key(st, en);
    p->s_h = get_hash(en);
    p->s = en;
    p->pos = 0;
    p->next = NULL;

    set<NodePtr> que;
    que.insert(NodePtr(p));
    Node* ans = NULL;

    while (!que.empty()) {
        Node* p = que.begin()->p;
        que.erase(que.begin());

        printf("q.begin(): p->s = %s p->key=%d p->pos=%d    que.size=%u\n", p->s.c_str(), p->key, p->pos, que.size());

        for (int i = 0; i < N - 1; i ++) {
            if (i == p->pos) {
                printf("    i = %d, continue\n", i);
                continue;
            }
            Node* q = new Node();
            q->s = p->s;
            swap(q->s[i], q->s[p->pos]);
            swap(q->s[i + 1], q->s[p->pos + 1]);
            q->key = get_key(st, q->s);
            if (q->key == 0) {
                ans = q;
                break;
            }
            q->s_h = get_hash(q->s);
            q->pos = i;
            q->next = p;

            if (q && p->next)
                printf("    q->s=%s, p->s = %s, p->next->s=%s\n", q->s.c_str(), p->s.c_str(), p->next->s.c_str());

            if (!cmp_eq(q, p->next)) {
                que.insert(NodePtr(q));
            } else {
                delete q;
            }
        }
        getchar();
        if (ans) {
            break;
        }
    }
    for (Node* p = ans; p; p = p->next) {
        printf("%s\n", p->s.c_str());
    }
    delete ans;
    while (!que.empty()) {
        delete que.begin()->p;
        que.erase(que.begin());
    }
}

int main() {
    scanf("%d", &n);
    N = n * 2 + 2;
    string st(N, '_'), en(N, '_');
    for (int i = 0; i < n; i ++) {
        st[i] = 'O';
        st[i + n] = '*';
        en[2 + i * 2] = 'O';
        en[3 + i * 2] = '*';
    }
    printf("st = %s\n", st.c_str());
    printf("en = %s\n", en.c_str());
    init_hash();
    printf("%d\n", get_hash("__OOOOOOOO********"));
    printf("%d\n", get_hash("********OOOOOOOO__"));
    bfs(st, en);
    return 0;
}