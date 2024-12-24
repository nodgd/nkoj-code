#include <cstdio>
#include <cstdlib>

using namespace std;

int main() {
    int ans, Ans = 0;
    FILE *fout = fopen("output.txt", "r");
    fscanf(fout, "%d", &ans);
    printf("%d\n", ans == Ans ? 1 : 0);
    return 0;
}