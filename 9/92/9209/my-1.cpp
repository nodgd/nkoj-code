#include <cstdio>
#include <map>

using namespace std;

typedef unsigned int uint32;

int N;
map<uint32, uint32> se;
uint32 F0 = 0;
uint32 F1 = 0;

void insert_remove_section(uint32 l, uint32 r, int op) {
    uint32 f0 = 1;
    uint32 f1 = 0;
    uint32 cli = 0;
    uint32 cri = 0;
    for (int i = 31; i >= 0; i --) {
        uint32 tf0 = f0 + f1;
        uint32 tf1 = f0 + f1;
        if (l >> i & 1) {
            if (!cli) {
                tf0 --;
            } else {
                tf1 --;
            }
        }
        if (~r >> i & 1) {
            if (!cri) {
                tf1 --;
            } else {
                tf0 --;
            }
        }
        f0 = tf0;
        f1 = tf1;
        cli ^= l >> i & 1;
        cri ^= r >> i & 1;
    }
    if (op == 1) {
        F0 += f0;
        F1 += f1;
    } else {
        F0 -= f0;
        F1 -= f1;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        uint32 l, r;
        scanf("%u%u", &l, &r);
        map<uint32, uint32>::iterator ite = se.lower_bound(l);
        while (ite != se.end() && ite->first <= r) {
            r = r < ite->second ? ite->second : r;
            insert_remove_section(ite->first, ite->second, -1);
            se.erase(ite);
            ite = se.lower_bound(l);
        }
        ite = se.empty() ? se.end() : -- se.lower_bound(l);
        while (ite != se.end() && ite->first < l && ite->second >= l) {
            l = l > ite->first ? ite->first : l;
            r = r < ite->second ? ite->second : r;
            insert_remove_section(ite->first, ite->second, -1);
            se.erase(ite);
            ite = se.empty() ? se.end() : -- se.lower_bound(l);
        }
        insert_remove_section(l, r, 1);
        se[l] = r;
        printf("%llu\n", 1ull * F0 * F1);
    }
    return 0;
}