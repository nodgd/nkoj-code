#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

int n;
char s[15];

bool next_per() {
    int i, j;
    for (i = n - 2; i >= 0 && s[i] >= s[i + 1]; i --);
    if (i < 0) {
        return false;
    }
    for (j = n - 1; j > i && s[i] >= s[j]; j --);
    swap(s[i], s[j]);
    i ++;
    j = n - 1;
    while (i < j) {
        swap(s[i], s[j]);
        i ++;
        j --;
    }
    return true;
}

int main() {
    scanf("%s", s);
    n = strlen(s);
    do {
        printf("%s\n", s);
    } while (next_per());
    return 0;
}