#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(202307106);
char fn[1000];

const int MAX_N = 500000 + 5;
set<string> ds[5];

void load_old() {
    auto load_one = [] (string fname) {
        FILE *f = fopen(fname.c_str(), "r");
        if (!f) return 0;
        static char s[MAX_N];
        fscanf(f, "%s", s);
        string a = s;
        int n = a.size();
        int sid = n <= 10 ? 1 : n <= 20 ? 2 : n <= 2000 ? 3 : 4;
        ds[sid].insert(a);
        return n;
    };
    load_one("d2p1/d2p1.sample-1.in");
    load_one("d2p1/d2p1.sample-2.in");
    for (int pid = 1, sid = 1; pid <= 112; pid ++) {
        for (; ; sid ++) {
            sprintf(fn, "d2p1/d2p1.%d-%02d.in", sid, pid);
            if (load_one(fn)) break;
        }
    }

    fprintf(stderr, "load_old: ");
    for (int sid = 1; sid <= 4; sid ++) {
        fprintf(stderr, "%d, ", ds[sid].size());
    }
    fprintf(stderr, "\n");
}

void gen_small() {
    static char s[MAX_N];
    for (int n = 1; n <= 5; n ++) {
        for (int x = 0; x < 1 << n; x ++) {
            for (int i = 0; i < n; i ++) {
                s[i] = (x >> i & 1) + '0';
            }
            s[n] = 0;
            ds[1].insert(string(s));
        }
    }

    auto rand_many = [] (int n, int pcnt) {
        for (int pid = 1; pid <= pcnt; pid ++) {
            int x = Rand() % (1 << n);
            for (int i = 0; i < n; i ++) {
                s[i] = (x >> i & 1) + '0';
            }
            s[n] = 0;
            int sid = n <= 10 ? 1 : n <= 20 ? 2 : n <= 2000 ? 3 : 4;
            ds[sid].insert(string(s));
        }
    };
    
    rand_many(10, 10);
    rand_many(16, 5);
    rand_many(18, 5);
    rand_many(20, 10);
}

void gen_corner() {
    static char s[MAX_N];
    auto gen_alleq = [] (int n, int c) {
        for (int i = 0; i < n; i ++) s[i] = '0' + c;
        s[n] = 0;
        int sid = n <= 10 ? 1 : n <= 20 ? 2 : n <= 2000 ? 3 : 4;
        ds[sid].insert(string(s));
    };
    gen_alleq(10, 0);
    gen_alleq(10, 1);
    gen_alleq(10, 0);
    gen_alleq(10, 1);
    gen_alleq(2000, 0);
    gen_alleq(2000, 1);
    gen_alleq(200000, 0);
    gen_alleq(200000, 1);

    auto gen_few_independent = [] (int n, int c) {
        c += '0';
        for (int i = 0; i < n; i ++) s[i] = c ^ 1;
        int m = n <= 20 ? Rand() % 3 + 1 : 
                Rand() % (n / 100) + 1;
        for (int i = 0, j; i < m; i ++) {
            while (1) {
                j = Rand() % (n - 2) + 1;
                if (s[j - 1] == c) continue;
                if (s[j + 1] == c) continue;
                break;
            }
            s[j] = c;
        }
        s[n] = 0;
        int sid = n <= 10 ? 1 : n <= 20 ? 2 : n <= 2000 ? 3 : 4;
        ds[sid].insert(string(s));
    };
    gen_few_independent(10, 0);
    gen_few_independent(10, 0);
    gen_few_independent(10, 1);
    gen_few_independent(10, 1);
    gen_few_independent(20, 0);
    gen_few_independent(20, 0);
    gen_few_independent(20, 1);
    gen_few_independent(20, 1);
    gen_few_independent(2000, 0);
    gen_few_independent(2000, 0);
    gen_few_independent(2000, 1);
    gen_few_independent(2000, 1);
    gen_few_independent(200000, 0);
    gen_few_independent(200000, 0);
    gen_few_independent(200000, 1);
    gen_few_independent(200000, 1);

    auto gen_few_continuous = [] (int n, int c) {
        int m = n <= 20 ? Rand() % 3 + 1 : 
                n <= 2000 ? Rand() % 20 + 1 :
                Rand() % 50 + 1;
        for (int i = 0; i < n; i ++) s[i] = 0;
        for (int i = 1, j; i <= m * 2; i ++) {
            do {
                j = Rand() % n;
            } while (s[j]);
            s[j] = 1;
        }
        for (int i = 1; i < n; i ++) s[i] ^= s[i - 1];
        for (int i = 0; i < n; i ++) s[i] += '0', s[i] ^= c;
        s[n] = 0;
        int sid = n <= 10 ? 1 : n <= 20 ? 2 : n <= 2000 ? 3 : 4;
        ds[sid].insert(string(s));
    };

    gen_few_continuous(10, 0);
    gen_few_continuous(10, 0);
    gen_few_continuous(10, 1);
    gen_few_continuous(10, 1);
    gen_few_continuous(20, 0);
    gen_few_continuous(20, 0);
    gen_few_continuous(20, 1);
    gen_few_continuous(20, 1);
    gen_few_continuous(2000, 0);
    gen_few_continuous(2000, 0);
    gen_few_continuous(2000, 1);
    gen_few_continuous(2000, 1);
    gen_few_continuous(200000, 0);
    gen_few_continuous(200000, 0);
    gen_few_continuous(200000, 1);
    gen_few_continuous(200000, 1);

    auto gen_mod_a_eq_b = [] (int n, int a, int b) {
        for (int i = 0; i < n; i ++) s[i] = (i % a == b) + '0';
        s[n] = 0;
        int sid = n <= 10 ? 1 : n <= 20 ? 2 : n <= 2000 ? 3 : 4;
        ds[sid].insert(string(s));
    };
    gen_mod_a_eq_b(10, 2, 0);
    gen_mod_a_eq_b(10, 2, 1);
    gen_mod_a_eq_b(10, 3, 0);
    gen_mod_a_eq_b(10, 3, 1);
    
    gen_mod_a_eq_b(20, 2, 0);
    gen_mod_a_eq_b(20, 2, 1);
    gen_mod_a_eq_b(20, 3, 0);
    gen_mod_a_eq_b(20, 3, 1);
    gen_mod_a_eq_b(20, 4, 0);
    gen_mod_a_eq_b(20, 4, 1);
    gen_mod_a_eq_b(20, 5, 0);
    gen_mod_a_eq_b(20, 5, 1);
    
    gen_mod_a_eq_b(2000, 2, 0);
    gen_mod_a_eq_b(2000, 2, 1);
    gen_mod_a_eq_b(2000, 3, 0);
    gen_mod_a_eq_b(2000, 3, 1);
    gen_mod_a_eq_b(2000, 4, 0);
    gen_mod_a_eq_b(2000, 4, 1);
    gen_mod_a_eq_b(2000, 5, 0);
    gen_mod_a_eq_b(2000, 5, 1);
    
    gen_mod_a_eq_b(200000, 2, 0);
    gen_mod_a_eq_b(200000, 2, 1);
    gen_mod_a_eq_b(200000, 3, 0);
    gen_mod_a_eq_b(200000, 3, 1);
    gen_mod_a_eq_b(200000, 4, 0);
    gen_mod_a_eq_b(200000, 4, 1);
    gen_mod_a_eq_b(200000, 5, 0);
    gen_mod_a_eq_b(200000, 5, 1);

    auto gen_rand = [] (int n) {
        for (int i = 0; i < n; i ++) s[i] = (Rand() & 1) + '0';
        s[n] = 0;
        int sid = n <= 10 ? 1 : n <= 20 ? 2 : n <= 2000 ? 3 : 4;
        ds[sid].insert(string(s));
    };
    gen_rand(2000);
    gen_rand(2000);
    gen_rand(200000);
    gen_rand(200000);
}

void gen_write() {
    for (int sid = 1; sid <= 4; sid ++) {
        int pid = 0;
        for (auto &s: ds[sid]) {
            sprintf(fn, "data/%d-%03d.in", sid, ++ pid);
            FILE *f = fopen(fn, "w");
            fprintf(f, "%s\n", s.c_str());
            fclose(f);
            sprintf(fn, "my-1.exe < data/%d-%03d.in > data/%d-%03d.out", sid, pid, sid, pid);
            system(fn);
        }
    }
}
void gen_sample() {
    vector<string> vs;
    vs.push_back("010110");
    vs.push_back("0101010101010101010");
    vs.push_back("0110110110110110110");
    if (1) {
        string s;
        for (int i = 0; i < 50; i ++) s += (Rand() & 1) + '0';
        vs.push_back(s);
    }

    for (int pid = 1; pid <= 4; pid ++) {
        sprintf(fn, "data/twosix%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%s\n", vs[pid - 1].c_str());
        fclose(f);
        sprintf(fn, "my-1.exe < data/twosix%d.in > data/twosix%d.ans", pid, pid);
        system(fn);
    }
}

int main() {
    gen_sample();
    load_old();
    gen_small();
    gen_corner();
    gen_write();
}
