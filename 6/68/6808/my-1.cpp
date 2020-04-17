#include <bits/stdc++.h>

using namespace std;

string a, b;

int main() {
    cin >> a;
    char x = '0';
    for (char y: a) {
        for (; x < y; x ++) b += '(';
        for (; x > y; x --) b += ')';
        b += y; 
    }
    for (; x > '0'; x --) b += ')';
    cout << b << endl;
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}