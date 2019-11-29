#include <bits/stdc++.h>

using namespace std;

typedef pair<int, int> Pii;

const int MAX_N = 100000 + 15;
const int B = 47;
const int P = 1000000007;

char a[MAX_N], b[MAX_N];
int N, son[MAX_N], bro[MAX_N];
int il[MAX_N], ir[MAX_N], ie[MAX_N];

int power_mod(int a, int b, int p) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % p;
        }
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return c;
}

pair<int, int> hash(int k, char s[]) {
    int val = 0, len = 0, rep = 0;
    for (int i = ir[k] + 1; i <= ie[k]; i ++) {
        rep = (rep * 10ll + (s[i] - '0' + 1)) % (P - 1);

        
    }
}

pair<int, int> solve(char s[]) {
    int len = strlen(s + 1);
    for (; len >= 1 && a[len] < ' '; len --);
    s[0] = '(';
    s[len + 1] = ')';
    s[len + 2] = '1';
    stack<int> st;
    for (int i = 0; s[i]; i ++) {
        if (s[i] == '(') {
            N ++;
            il[N] = i;
            if (s.size()) {
                bro[N] = s.top();
                son[s.top()] = N;
            }
            s.push(N);
        } else if (a[i] == ')') {
            ir[s.top()] = i;
        } else if ((a[i] >= '0' && a[i] <= '9' && (a[i + 1] < '0' || a[i + 1] > '9')) || a[i + 1] < ' ') {
            ie[s.top()] = i;
            s.pop();
        }
    }
    int val = 0, len = 0;
    return get_hash(1);
}

int main() {
    scanf("%s%s", a + 1, b + 1);
    pair<int, int> va = solve(a);
    pair<int, int> vb = solve(b);
    if (va == vb) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }
    return 0;
}