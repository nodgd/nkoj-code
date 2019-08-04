#include <cstdio>
#include <cstring>

using namespace std;

char s[20];

int main() {
    scanf("%s", s);
    int S = strlen(s);
    int sum = 0;
    for (int i = 0, j = 1; i < S - 1; i ++) {
        if ('0' <= s[i] && s[i] <= '9') {
            sum += (s[i] - '0') * j;
            j ++;
        }
    }
    sum %= 11;
    char ch = sum < 10 ? sum + '0' : 'X';
    if (ch == s[S - 1]) {
        printf("Right\n");
    } else {
        s[S - 1] = ch;
        printf("%s", s);
    }
    return 0;
}