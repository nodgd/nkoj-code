#include <bits/stdc++.h>

using namespace std;

int len;
char buf[1 << 20];

int main() {
    FILE *fin = fopen("nodgd_akioi_easy_easy_gogogo.txt", "r");
    if (!fin) {
        return 233;
    }
    while (len = fread(buf, 1, sizeof(buf), fin)) {
        fwrite(buf, 1, len, stdout);
    }
    return 0;
}