#include <cstdio>

using namespace std;

int len;
char buf[1 << 20];

int main() {
#ifdef DEBUG
    FILE *fin = fopen("nodgd_akioi_p11692.txt", "r");
#else
    FILE *fin = fopen("C:/Website/TouchStone/App_Data/Judge/nodgd_akioi_p11692.txt", "r");
#endif
    if (!fin) {
        return 233;
    }
    while (len = fread(buf, 1, sizeof(buf), fin)) {
        fwrite(buf, 1, len, stdout);
    }
    return 0;
}
