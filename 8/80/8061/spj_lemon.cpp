#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    FILE *fout = fopen(argv[2], "r");
    FILE *fans = fopen(argv[3], "r");
    int full_score = atoi(argv[4]);
    FILE *fsco = fopen(argv[5], "w");
    FILE *frep = fopen(argv[6], "w");
    double std_ans, user_ans;
    fscanf(fans, "%lf", &std_ans);
    if (fscanf(fout, "%lf", &user_ans) != 1) {
        fprintf(fsco, "0\n");
        fprintf(frep, "not found");
    } else if (abs(user_ans - std_ans) <= 1e-8 ||
        abs(user_ans - std_ans) / abs(std_ans) <= 1e-8) {
        fprintf(fsco, "%d\n", full_score);
        fprintf(frep, "ok\n");
    } else {
        fprintf(fsco, "0\n");
        fprintf(frep, "user_ans=%.10lf\nstd_ans=%.10lf\n", user_ans, std_ans);
    }
    return 0;
}