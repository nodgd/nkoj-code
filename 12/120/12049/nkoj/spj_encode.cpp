#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

FILE *fin, *fout, *fzip;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
#ifdef DEBUG
    printf("%s\n", rep);
#endif
    exit(0);
}

const int MAX_T = 2500 + 5;

int T, Q;
vector<string> m[MAX_T];
int Id[MAX_T];

void modify(string &b, string c, int ty) {
    for (int i = 0, k = 0; i < b.size(); i ++) {
        if (c[i] == '1') {
            if (ty == 1) {
                b[i] = '1';
            } else if (ty == 2) {
                b[i] = '0';
            } else if (ty == 3) {
                b[i] ^= 1;
            } else if (ty == 4) {
                b[i] = '0' + k, k ^= 1;
            } else if (ty == 5) {
                b[i] = '0' + (rand() / 13 & 1);
            }
        }
    }
}

int main() {
    srand(12049);
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
#ifdef DEBUG
    fzip = fopen("nodgd_akioi_p12049.txt", "w");
#else
    fzip = fopen("C:/Website/TouchStone/App_Data/Judge/nodgd_akioi_p12049.txt", "w");
#endif

    fscanf(fin, "%*s%d", &T);
    if (T != 2461) {
        quitf(0, "judge error, T");
    }
    for (int tid = 0; tid < T; tid ++) {
        Id[tid] = tid;
    }
    random_shuffle(Id, Id + T);

    for (int tid = 0; tid < T; tid ++) {
        fscanf(fin, "%*s");
        fscanf(fin, "%s", buf);
        string c(buf);
        int ty = tid % 5 + 1;
        if (fscanf(fout, "%d", &Q) != 1) {
            quitf(0, "invalid output, read Q failed");
        }
        if (Q < 0 || Q > 100) {
            quitf(0, "wrong answer, Q not in [0, 100]");
        }
        for (int i = 0; i < Q; i ++) {
            if (fscanf(fout, "%s", buf) != 1) {
                quitf(0, "invalid output, read string failed");
            }
            int len = strlen(buf);
            if (len != 31) {
                quitf(0, "invalid output, string length != 31");
            }
            for (int j = 0; j < len; j ++) {
                if (buf[j] < '0' || buf[j] > '1') {
                    quitf(0, "invalid output, string not in 01 string");
                }
            }
            string b(buf);
            modify(b, c, ty);
            m[tid].push_back(b);
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    fprintf(fzip, "receive %d\n", T);
    for (int tid = 0; tid < T; tid ++) {
        int id = Id[tid];
        int Q = m[id].size();
        fprintf(fzip, "%d\n", Q);
        for (int i = 0; i < Q; i ++) {
            fprintf(fzip, "%s\n", m[id][i].c_str());
        }
    }
    fclose(fzip);
    
    quitf(1, "ok");
    return 0;
}