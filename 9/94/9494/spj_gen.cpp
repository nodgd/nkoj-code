#include <bits/stdc++.h>

using namespace std;

char fn[1 << 10], buf[1 << 16], spj[1 << 16];
int spj_len;
long long ans;

int main() {
    FILE *f = fopen("spj_template.cpp", "r");
    fscanf(f, "%[^\n]\n", buf);
    spj_len = fread(spj, 1, 1 << 16, f);
    fclose(f);
    printf("spj_len=%d\n", spj_len);

    for (int pid = 1; pid <= 200; pid ++) {
        sprintf(fn, "data/%03d.out", pid);
        f = fopen(fn, "r");
        if (!f) continue;
        fscanf(f, "%s%lld", buf, &ans);
        fclose(f);
        printf("pid=%d, ans=%lld\n", pid, ans);
        
        sprintf(fn, "data/%03d.ans", pid);
        f = fopen(fn, "w");
        fprintf(f, "long long ans = %lld;\n\n", ans);
        fwrite(spj, 1, spj_len, f);
        fclose(f);
    }
    return 0;
}