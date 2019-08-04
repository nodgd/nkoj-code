#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

int n;
char s[15];
bool used[15];
void permutation(int i) {
    if (n == i) {
        printf("%s\n", s);
    } else {
        for (int j = 0; j < n; j ++) {
            if (!used[j]) {
                s[i] = 'A' + j;
                used[j] = true;
                permutation(i + 1);
                used[j] = false;
            }
        }
    }
}

int main() {
    scanf("%s", s);
    n = strlen(s);
    permutation(0);
    return 0;
}