#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fzip;
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}
mt19937 Rand(0x9420B);

const int MAX_T = 100000 + 5;
const int LEN = 128;

int T;
char buf[1 << 20];
bitset<LEN> s[MAX_T];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0);
    }
    
    fscanf(fin, "%s%d", buf, &T);
    for (int i = 1; i <= T; i ++) {
        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != LEN) {
            judge_exit(0);
        }
        for (int j = 0; j < LEN; j ++) {
            if (buf[j] != '0' && buf[j] != '1') {
                judge_exit(0);
            }
        }
        s[i] = bitset<LEN>(buf);
    }

    shuffle(s + 1, s + 1 + T, Rand);
    fzip = fopen("nodgd_akioi_easy_easy_gogogo.txt", "w");
    fprintf(fzip, "decode %d\n", T);
    for (int i = 1; i <= T; i ++) {
        fprintf(fzip, "%s\n", s[i].to_string().c_str());
    }
    fclose(fzip);
    
    judge_exit(1);
    return 0;
}