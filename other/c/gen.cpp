#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

int Z = 26 + 26 + 10;
char z[100];

char a[6000 + 5];

int main() {
    srand(time(0));
    for (int i = 0; i < 26; i ++) {
        z[i] = 'A' + i;
        z[i + 26] = 'a' + i;
    }
    for (int i = 0; i < 10; i ++) {
        z[i + 52] = '0' + i;
    }
    int c = 9;
    int n = 3000;
    int k = 2712;
    char buf[100];
    sprintf(buf, "data/data%d.in", c);
    FILE* f = fopen(buf, "w");
    for (int i = 0; i < n; i ++) {
        a[i] = i < k ? z[rand() % Z] : a[i - k];
    }
    fprintf(f, "%s\n", a);
    int ans = rand() % n;
    for (int i = 0; i < ans; i ++) {
        a[i + n] = a[i];
    }
    fprintf(f, "%s\n", a + ans);
    fclose(f);
    sprintf(buf, "my-1.exe < data/data%d.in > data/data%d.ans", c, c);
    system(buf);
    return 0;
}