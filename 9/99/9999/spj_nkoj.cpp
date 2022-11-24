#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

using namespace std;

const char week[8][10] = {
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
};

char a[1 << 20], b[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}
int main() {
    time_t now = time(0);

    FILE *fout = fopen("output.txt", "r");
    if (!fout) judge_exit(0);
    if (fscanf(fout, "%[^\n]\n", a) != 1) judge_exit(0);
    for (int i = 0; i <= 1; i ++, now --) {
        tm *dt = localtime(&now);
        sprintf(b, "%04d/%02d/%02d %02d:%02d:%02d %s", 
            1900 + dt->tm_year, 1 + dt->tm_mon, dt->tm_mday, 
            dt->tm_hour, dt->tm_min, dt->tm_sec, week[dt->tm_wday]
        );
        if (strcmp(a, b) == 0) judge_exit(1);
    }
    judge_exit(0);
}