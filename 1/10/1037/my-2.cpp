#include <iostream>
#include <cstring>

using namespace std;

const int MAX_N = 200 + 5;

char a[MAX_N];
char b[MAX_N];

int init(char c[]) {
    int i;
    for (i = 0; ; i ++) {
        if (c[i] == '.' || c[i] == '\0') {
            c[i] = '.';
            break;
        }
    }
    int len = strlen(c);
    while (len > i && c[len - 1] == '0') {
        c[-- len] = '\0';
    }
    return i;
}

int cmp(char a[], char b[]) {
    int dot_a = init(a);
    int dot_b = init(b);
    if (dot_a < dot_b) {
        return -1;
    } else if (dot_a > dot_b) {
        return 1;
    } else {
        return strcmp(a,b);
    }
}

int main() {
    cin >> a >> b;
    cout << "<=>"[cmp(a,b) + 1];
    return 0;
}