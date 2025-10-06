#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout;
char fn[1000], buf[1 << 20];

int main() {
    auto to_pid = [] (int i) -> string {
        if (i < 26) return string(1, 'a' + i);
        return string(1, 'a' + i / 26 - 1) + string(1, 'a' + i % 26);
    };
    for (int sid = 0; sid <= 10; sid ++) {
        vector<int> pids;
        for (int pid = 0; pid <= 100; pid ++) {
            sprintf(fn, "data/opi%d%s.in", sid, to_pid(pid).c_str());
            fin = fopen(fn, "r");
            if (fin) {
                printf("%s\n", fn);
                pids.push_back(pid);
            }
            fclose(fin);
        }
        // random_shuffle(pids.begin(), pids.end());
        for (int l = 0, r; l < pids.size(); l = r) {
            r = min(l + 10, (int)pids.size());

            sprintf(fn, "ata/%d-%d.in", sid, l / 10);
            fout = fopen(fn, "w");
            fprintf(fout, "%d\n", r - l);
            for (int k = l; k < r; k ++) {
                sprintf(fn, "data/opi%d%s.in", sid, to_pid(pids[k]).c_str());
                fin = fopen(fn, "r");
                int N, L;
                fscanf(fin, "%d%d", &N, &L);
                fprintf(fout, "%d %d\n", N, L);
                for (int i = 1; i <= N; i ++) {
                    fscanf(fin, "%s", buf);
                    fprintf(fout, "%s\n", buf);
                }
                fclose(fin);
            }
            fclose(fout);

            sprintf(fn, "ata/%d-%d.out", sid, l / 10);
            fout = fopen(fn, "w");
            for (int k = l; k < r; k ++) {
                sprintf(fn, "data/opi%d%s.out", sid, to_pid(pids[k]).c_str());
                fin = fopen(fn, "r");
                fscanf(fin, "%s", buf);
                fprintf(fout, "%s\n", buf);
                fclose(fin);
            }
            fclose(fout);
        }
    }
    return 0;
}