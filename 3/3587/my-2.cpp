//错误的典范
#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

int n;
char s[15];
void permutation(int i) {
    if (n == i) {
        printf("%s\n", s);
    } else {
        for (int j = i; j < n; j ++) {
            swap(s[i], s[j]);
            permutation(i + 1);
            swap(s[i], s[j]);
        }
    }
}

int main() {
    scanf("%s", s);
    n = strlen(s);
    permutation(0);
    return 0;
}