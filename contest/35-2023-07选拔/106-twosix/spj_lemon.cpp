#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;
void quitf(int sco, const char* rep) {
    fprintf(fsco, "%d\n", sco);
    fprintf(frep, "%s\n", rep);
    exit(0);
}

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

    int Ans1 = -1, Ans2 = -2;
    int ans1 = -2, ans2 = -2;
    if (fscanf(fout, "%d%d", &ans1, &ans2) != 2) {
        quitf(0, "read two answer failed");
    }
    fscanf(fans, "%d%d", &Ans1, &Ans2);

    int sco = 0;
    string rep;
    if (Ans1 == ans1) {
        rep += "ans1: ok\n";
        sco += full_score >> 1;
    } else {
        rep += "ans1: user=" + to_string(ans1) + ", std=" + to_string(Ans1) + "\n";
    }
    if (Ans2 == ans2) {
        rep += "ans2: ok\n";
        sco += full_score >> 1;
    } else {
        rep += "ans2: user=" + to_string(ans2) + ", std=" + to_string(Ans2) + "\n";
    }

    quitf(sco, rep.c_str());
    return 0;
}