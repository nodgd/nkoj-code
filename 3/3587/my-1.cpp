#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

int n;
char s[15];

int main() {
    scanf("%s", s);
    n = strlen(s);
    do {
        printf("%s\n", s);
    } while (next_permutation(s, s + n));
    return 0;
}