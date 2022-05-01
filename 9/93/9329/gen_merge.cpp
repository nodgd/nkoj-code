#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x93cccc);
char fn[1000], buf[128 << 20];
int pid;
const char from_folder[] = "data.old/";
const char to_folder[] = "data/";

void gen_one(vector<string> from_list, string to_name) {
    int len_i = 0, len_o = 0;
    int T = from_list.size();
    FILE *F = fopen((to_folder + to_name + ".in").c_str(), "wb");
    fprintf(F, "%d\n", T);
    for (string from_name: from_list) {
        FILE *f = fopen((from_folder + from_name + ".in").c_str(), "r");
        int len = fread(buf, 1, sizeof(buf), f);
        len_i += len;
        fwrite(buf, 1, len, F);
    }
    fclose(F);
    F = fopen((to_folder + to_name + ".out").c_str(), "wb");
    for (string from_name: from_list) {
        FILE *f = fopen((from_folder + from_name + ".out").c_str(), "r");
        int len = fread(buf, 1, sizeof(buf), f);
        len_o += len;
        fwrite(buf, 1, len, F);
    }
    fclose(F);
    fprintf(stderr, "from_list=[");
    for (string from_name: from_list) fprintf(stderr, "%s,", from_name.c_str());
    fprintf(stderr, "], to_name=%s, len=%d,%d\n", to_name.c_str(), len_i, len_o);
}

void gen_one_sub(const char* fmt, int n, int m, int t) {
    vector<int> p[1000];
    for (int j = 1, i; j <= n; j ++) {
        do i = Rand() % m + 1;
        while (j <= m * t && p[i].size() >= t);
        p[i].push_back(j);
    }
    for (int i = 1, j; i <= m; i ++) {
        while (p[i].size() < t) {
            do {
                j = Rand() % n + 1;
                for (int jj: p[i]) {
                    if (j == jj) {
                        j = 0;
                        break;
                    }
                }
            } while (!j);
            p[i].push_back(j);
        }
        shuffle(p[i].begin(), p[i].end(), Rand);
        p[i].resize(t);
    }
    for (int i = 1; i <= m; i ++) {
        vector<string> from_list;
        for (int j: p[i]) {
            sprintf(fn, fmt, j);
            from_list.push_back(string(fn));
        }
        sprintf(fn, "%d", ++ pid);
        string to_name(fn);
        gen_one(from_list, to_name);
    }
}

int main() {
    gen_one_sub("02-%02d", 19, 2, 5);
    gen_one_sub("03-%02d", 18, 7, 5);
    gen_one_sub("01-%02d", 18, 2, 5);
    gen_one_sub("04-%02d", 48, 9, 5);
    return 0;
}