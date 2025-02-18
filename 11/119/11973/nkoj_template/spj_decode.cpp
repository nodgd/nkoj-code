const int nkoj_case_id = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <numeric>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <random>

using namespace std;

const int ROI_cmd_n = 120;
const string ROI_cmd[125] = {
    "gen_sample",
    "gen mode=rand n=5000 k=1",
    "gen mode=rand n=5000 k=1 randstart",
    "gen_nb -t=500 -minn=4 -maxn=10 -k=1",
    "gen_nb -t=100 -maxn=50 -k=1",
    "gen mode=rand n=5000 k=2",
    "gen mode=rand n=5000 k=2 randstart",
    "gen_nb -t=833 -minn=4 -maxn=6 -k=2",
    "gen_nb -t=500 -minn=7 -maxn=10 -k=2",
    "gen_nb -t=100 -minn=30 -maxn=50 -k=2",
    "gen mode=rand n=300000 k=150000",
    "gen mode=rand n=300000 k=150000 maxwidth=200000 randstart",
    "gen mode=rand n=300000 k=150000 left=1 right=250000 start=200000",
    "gen_nb -t=10000 -maxn=30 -k_is_n_div_2",
    "gen_nb -t=1000 -minn=200 -maxn=300 -k_is_n_div_2",
    "gen_nb -t=100 -minn=2000 -maxn=3000 -k_is_n_div_2",
    "gen_nb -t=714 -maxn=7",
    "gen mode=rand n=1000000000 k=300000 mindist=2 right=999999999",
    "gen mode=rand n=10000000 k=300000 mindist=2 right=9999999",
    "gen mode=rand n=1000000 k=300000 mindist=2 right=999999",
    "gen mode=rand n=1000000000 k=300000 mindist=2 right=599999",
    "gen mode=rand n=1000000000 k=300000 mindist=2 right=1000000",
    "gen mode=rand n=1000000000 k=300000 mindist=2 left=999000000 right=999999999",
    "gen mode=rand n=600000 k=300000 mindist=2 right=599999",
    "gen_nb -t=30000 -maxn=10 -no_adj",
    "gen_nb -t=1000 -minn=200 -maxn=300 -no_adj",
    "gen_nb -t=100 -minn=2000 -maxn=3000 -no_adj",
    "gen_nb -t=10000 -mink=20 -maxk=30 -no_adj",
    "gen_nb -t=1000 -mink=200 -maxk=300 -no_adj",
    "gen_nb -t=100 -mink=2000 -maxk=3000 -no_adj",
    "gen mode=rand n=1000000000 k=300000 maxwidth=500000000",
    "gen mode=rand n=1000000 k=300000 maxwidth=500000",
    "gen mode=rand n=2000000 k=300000 maxwidth=1000000",
    "gen mode=rand n=4000000 k=300000 maxwidth=2000000",
    "gen mode=rand n=1000000000 k=300000 maxwidth=700000",
    "gen mode=rand n=1000000000 k=300000 left=1 right=500000",
    "gen mode=rand n=1000000000 k=300000 left=1 right=500000 start=999500000",
    "gen mode=rand n=1000000000 k=300000 maxwidth=300000",
    "gen mode=rand n=600000 k=300000 maxwidth=300000",
    "gen_nb -t=30000 -maxn=10 -half_length",
    "gen_nb -t=1000 -minn=200 -maxn=300 -half_length",
    "gen_nb -t=100 -minn=2000 -maxn=3000 -half_length",
    "gen_nb -t=10000 -mink=20 -maxk=30 -half_length",
    "gen_nb -t=1000 -mink=200 -maxk=300 -half_length",
    "gen_nb -t=100 -mink=2000 -maxk=3000 -half_length",
    "gen mode=rand n=5000 k=1000 right=4000",
    "gen mode=rand n=5000 k=1500 right=3500",
    "gen mode=rand n=5000 k=2000 right=3000",
    "gen mode=rand n=5000 k=2500 right=2500",
    "gen mode=rand n=5000 k=1500 right=1800",
    "gen mode=rand n=5000 k=1000 left=2500 right=4000",
    "gen_nb -t=625 -maxn=8 -empty_end",
    "gen_nb -t=500 -maxn=10 -empty_end",
    "gen_nb -t=100 -maxn=50 -empty_end",
    "gen_nb -t=50 -maxn=100 -empty_end",
    "gen mode=rand n=100 k=30",
    "gen mode=rand n=100 k=10",
    "gen mode=rand n=100 k=40",
    "gen mode=rand n=100 k=50",
    "gen mode=rand n=100 k=20 maxwidth=30 randstart",
    "gen mode=rand n=100 k=30 left=1 right=50 start=75",
    "gen mode=rand n=100 k=40 left=1 right=60",
    "gen mode=rand n=100 k=30 left=50 right=100",
    "gen mode=rand n=100 k=40 maxwidth=40 randstart",
    "gen_nb -t=10 -maxn=10",
    "gen_nb -t=5 -maxn=20",
    "gen mode=rand n=5000 k=100",
    "gen mode=rand n=5000 k=1000",
    "gen mode=rand n=5000 k=1500",
    "gen mode=rand n=5000 k=2000",
    "gen mode=rand n=5000 k=2300",
    "gen mode=rand n=5000 k=1000 maxwidth=3500 randstart",
    "gen mode=rand n=5000 k=1300 maxwidth=2000 randstart",
    "gen mode=rand n=5000 k=2000 left=1 right=3000 start=4000",
    "gen mode=rand n=5000 k=2100 maxwidth=2100 randstart",
    "gen mode=rand n=5000 k=1700 left=1 right=2500",
    "gen mode=rand n=5000 k=1200 left=3000 right=5000",
    "gen_nb -t=500 -maxn=10",
    "gen_nb -t=50 -maxn=100",
    "gen mode=rand n=300000 k=10000",
    "gen mode=rand n=300000 k=50000",
    "gen mode=rand n=300000 k=80000",
    "gen mode=rand n=300000 k=120000",
    "gen mode=rand n=300000 k=150000 maxwidth=170000 randstart",
    "gen mode=rand n=300000 k=50000 maxwidth=200000 randstart",
    "gen mode=rand n=300000 k=80000 maxwidth=100000 randstart",
    "gen mode=rand n=300000 k=100000 left=1 right=200000 start=200000",
    "gen mode=rand n=300000 k=90000 left=1 right=150000",
    "gen mode=rand n=300000 k=110000 left=130000 right=300000",
    "gen mode=rand n=300000 k=140000 maxwidth=140000 randstart",
    "gen_nb -t=30000 -maxn=10",
    "gen_nb -t=3000 -minn=50 -maxn=100",
    "gen_nb -t=300 -minn=500 -maxn=1000",
    "gen mode=rand n=1000000000 k=5000",
    "gen mode=rand n=30000 k=5000",
    "gen mode=rand n=1000000000 k=5000 maxwidth=7000 randstart",
    "gen mode=rand n=1000000000 k=5000 maxwidth=10000 randstart",
    "gen mode=rand n=1000000000 k=5000 left=1 right=20000 start=999990000",
    "gen mode=rand n=1000000000 k=5000 left=1 right=15000",
    "gen mode=rand n=1000000000 k=5000 left=999975000 right=1000000000",
    "gen mode=rand n=1000000000 k=5000 maxwidth=5000 randstart",
    "gen_nb -t=100 -maxk=50",
    "gen_nb -t=100 -maxn=100 -maxk=50",
    "gen mode=rand n=1000000000 k=300000",
    "gen mode=rand n=600000 k=300000",
    "gen mode=rand n=1000000 k=300000",
    "gen mode=rand n=1000000000 k=300000 maxwidth=500000 randstart",
    "gen mode=rand n=1000000000 k=300000 maxwidth=800000 randstart",
    "gen mode=rand n=1000000000 k=300000 maxwidth=1000000 randstart",
    "gen mode=rand n=1000000000 k=300000 maxwidth=2000000 randstart",
    "gen mode=rand n=1000000000 k=300000 left=1 right=800000 start=999600000",
    "gen mode=rand n=1000000000 k=300000 left=1 right=1000000",
    "gen mode=rand n=1000000000 k=300000 left=998000000 right=1000000000",
    "gen mode=rand n=1000000000 k=300000 maxwidth=300000 randstart",
    "gen_nb -t=30000 -maxn=30 -maxk=10",
    "gen_nb -t=30000 -maxk=10",
    "gen_nb -t=3000 -maxn=300 -mink=50 -maxk=100",
    "gen_nb -t=3000 -mink=50 -maxk=100",
    "gen_nb -t=300 -maxn=3000 -mink=500 -maxk=1000",
    "gen_nb -t=300 -mink=500 -maxk=1000"
};

/*
 * simulate testlib.h 
 * class random_t { ... }
 */
struct testlib_random_t {   
    mt19937_64 Rand;
    testlib_random_t() : Rand(11973) {}
    long long next(long long from, long long to) {
        return Rand() % (to - from + 1) + from;
    }
} rnd;

namespace ROI_gen {
    #define ff first
    #define ss second

    map<string, string> params;

    long long get(string name, long long def = 0) {
        if (params.count(name)) {
            return stoll(params[name]);
        } else {
            return def;
        }
    }

    bool get_flag(string name) {
        if (params.count(name)) {
            return true;
        } else {
            return false;
        }
    }

    const int maxn = 1000'000'000;
    const int maxk = 1000'000;

    int main(int argc, char* argv[], stringstream &stst) {
        // registerGen(argc, argv, 1);
        for (int i = 1; i < argc; i++) {
            string s = string(argv[i]);
            if (s.find("=") != string::npos) {
                auto pos = s.find("=");
                params[s.substr(0, pos)] = s.substr(pos + 1);
            } else {
                params[s] = "";
            }
        }

        string mode = params["mode"];

        int n = get("n", maxn);
        int k = get("k", maxk);
        int mindist = get("mindist", 1);
        int maxwidth = get("maxwidth", n);
        int left = get("left", 1);
        int right = get("right", n);
        if (right - left > maxwidth - 1) {
            left = rnd.next(left, right - maxwidth + 1);
            right = left + maxwidth - 1;
        }
        right -= (k - 1) * (mindist - 1);
        bool rand_start = get_flag("randstart");
        int start = get("start", -1);

        vector<int> ans;
        if (mode == "rand") {
            map<int,int> used;
            while (ans.size() < k) {
                int x = rnd.next(left, right);
                if (used.find(x) == used.end()) {
                    used[x] = 1;
                    ans.push_back(x);
                }
            }
        }

        sort(ans.begin(), ans.end());
        for (int i = 0; i < k; i++) {
            ans[i] += i * (mindist - 1);
        }

        if (start != -1) {
            for (int i = 0; i < k; i++) {
                ans[i] = (ans[i] + start - 1) % n + 1;
            }
            sort(ans.begin(), ans.end());
        } else if (rand_start) {
            int st = rnd.next(1, n);
            for (int i = 0; i < k; i++) {
                ans[i] = (ans[i] + st - 1) % n + 1;
            }
            sort(ans.begin(), ans.end());
        }

        stst << "1\n"; // This generator makes only one test
        stst << n << " " << k << "\n";
        for (int i = 0; i < k; i++) {
            stst << ans[i];
            if (i + 1 == k) {
                stst << "\n";
            } else {
                stst << " ";
            }
        }

        return 0;
    }
}

namespace ROI_gen_nb {
    #define ff first
    #define ss second
    #define szof(_x) ((int) (_x).size())

    typedef long long ll;
    const int INF = 1e9 + 7;
    const ll INFL = 1e18 + 123;
    const double PI = atan2(0, -1);

    vector<int> gen_partition(int tot, int parts) {
        vector<int> splits = {0, tot};
        for (int i = 0; i < parts - 1; ++i) {
            splits.push_back(rnd.next(0, tot));
        }
        sort(splits.begin(), splits.end());

        vector<int> ret;
        for (int i = 0; i < parts; ++i) {
            ret.push_back(splits[i + 1] - splits[i]);
        }

        return ret;
    }

    map<string, string> params;

    template<typename Ty> 
    Ty opt(string name) {
        stringstream s;
        s << params[name];
        Ty v;
        s >> v;
        return v;
    }

    bool has_opt(string name) {
        if (params.count(name)) {
            return true;
        } else {
            return false;
        }
    }

    int main(int argc, char* argv[], stringstream &stst) {
        // registerGen(argc, argv, 1);
        for (int i = 1; i < argc; i++) {
            string s = string(argv[i]);
            if (s.find("=") != string::npos) {
                auto pos = s.find("=");
                string ver = s.substr(0, pos);
                if (ver[0] == '-') ver = ver.substr(1);
                params[ver] = s.substr(pos + 1);
            } else {
                if (s[0] == '-') s = s.substr(1);
                params[s] = "";
            }
        }

        int t = opt<int>("t");
        stst << t << "\n";

        int minn = 2;
        if (has_opt("minn")) {
            minn = opt<int>("minn");
        }
        int maxn = 1'000'000'000;
        if (has_opt("maxn")) {
            maxn = opt<int>("maxn");
        }
        int mink = 1, maxk = 300'000;
        if (has_opt("k")) {
            mink = maxk = opt<int>("k");
        }
        if (has_opt("mink")) {
            mink = opt<int>("mink");
        }
        if (has_opt("maxk")) {
            maxk = opt<int>("maxk");
        }

        for (int tn = 1; tn <= t; ++tn) {
            int n = rnd.next(max(minn, mink * 2), maxn);
            int k = rnd.next(mink, min(maxk, n / 2));

            if (has_opt("k_is_n_div_2")) {
                n = rnd.next((minn + 1) / 2, maxn / 2) * 2;
                k = n / 2;
            }

            stst << n << " " << k << "\n";
            vector<int> arr;

            if (has_opt("no_adj") || has_opt("half_length") || has_opt("empty_end")) {
                vector<int> parts(k + 1);
                if (has_opt("no_adj")) {
                    fill(parts.begin() + 1, parts.end(), 2);
                } else if (has_opt("half_length")) {
                    fill(parts.begin() + 1, parts.end(), 1);
                    int q = (n + 1) / 2;
                    parts[0] += rnd.next(0, q);
                    parts[k] += q - parts[0];
                } else if (has_opt("empty_end")) {
                    fill(parts.begin() + 1, parts.end(), 1);
                    parts[k] += k;
                }

                auto tmp = gen_partition(n - accumulate(parts.begin(), parts.end(), 0), k + 1);
                for (int i = 0; i <= k; ++i) {
                    parts[i] += tmp[i];
                }
                arr.push_back(parts[0]);
                for (int i = 1; i < k; ++i) {
                    arr.push_back(arr.back() + parts[i]);
                }
            } else {
                map<int,int> have;
                while (szof(have) < k) {
                    int x = rnd.next(0, n - 1);
                    have[x] = 1;
                }
                arr.clear();
                for (auto t: have) {
                    arr.push_back(t.first);
                }
            }

            for (int i = 0; i < k; ++i) {
                stst << arr[i] + 1;
                if (i < k - 1) {
                    stst << " ";
                }
            }
            stst << "\n";
        }
        return 0;
    }
}

stringstream stst;

void run_gen() {
    int para_n = 0;
    static char* para[100];
    string cmd = ROI_cmd[nkoj_case_id];
    while (cmd.size()) {
        auto pos = cmd.find(' ');
        string s = pos == string::npos ? cmd : cmd.substr(0, pos);
        char *p = new char[100];
        memset(p, 0, sizeof(char) * 100);
        strcpy(p, s.c_str());
        para[para_n ++] = p;
        cmd = cmd.substr(s.size());
        if (cmd.size() && cmd[0] == ' ') {
            cmd = cmd.substr(1);
        }
    }
    if (strcmp(para[0], "gen_sample") == 0) {
        stst << "2\n2 1\n1\n5 2\n1 4\n";
    } else if (strcmp(para[0], "gen") == 0) {
        ROI_gen::main(para_n, para, stst);
    } else {
        ROI_gen_nb::main(para_n, para, stst);
    }
}

int main() {
    static FILE *fin, *fout;
    static char buf[1 << 20];
    static auto quitf = [] (int sco, const char* rep) {
        printf("%d\n", sco);
#ifdef DEBUG
        printf("%s\n", rep);
#endif
        exit(0);
    };

    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    static int T, nk[300005][2];
    static vector<int> arr[300005];
    int n, k, x;
    fscanf(fin, "%d%d", &x, &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &n, &k);
        nk[tid][0] = n;
        nk[tid][1] = k;
        int la = 0;
        for (int i = 0; i < k; i ++) {
            fscanf(fin, "%d", &x);
            if (fscanf(fout, "%d", &x) != 1) {
                quitf(0, "invalid output, read x failed");
            }
            if (x < 1 || x > n) {
                quitf(0, "invalid output, out of range");
            }
            if (x <= la) {
                quitf(0, "invalid output, not increasing");
            }
            arr[tid].push_back(x);
            la = x;
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    
    static int Id[300005];
    for (int i = 1; i <= T; i ++) Id[i] = i;
    shuffle(Id + 1, Id + 1 + T, mt19937(0x11973));

    run_gen();
    stst >> x;
    if (x != T) {
        fprintf(stderr, "x=%d, T=%d\n", x, T);
        quitf(0, "judge error: T error");
    }
    for (int tid = 1; tid <= T; tid ++) {
        int id = Id[tid];
        stst >> n >> k;
        if (n != nk[id][0] || k != nk[id][1]) {
            quitf(0, "judge error: n,k error");
        }
        for (int i = 0; i < k; i ++) {
            stst >> x;
            if (x != arr[id][i]) {
                quitf(0, "wrong answer, bad decode");
            }
        }
    }

    quitf(1, "ok");
    return 0;
}