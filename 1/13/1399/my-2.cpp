#include <cstdio>
#include <cstring>

using namespace std;

char a[205];
char b[10];
int n, id, ans;

void find(int i) {
    if (i == n) {
        id ++;
        if (strcmp(a, b) == 0) {
            ans = id;
        }
        return;
    }
    for (char c = i == 0 ? 'a' : b[i - 1] + 1; c <= 'z'; c ++) {
        b[i] = c;
        find(i + 1);
    }
}

int main() {
    scanf("%s", a);
    for (n = 1; n <= 6; n ++) {
        find(0);
    }
    printf("%d\n", ans);
    return 0;
}