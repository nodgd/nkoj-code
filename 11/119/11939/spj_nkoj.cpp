#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>

#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <array>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(double sco, const char* rep) {
    printf("%.20lf\n", sco);
    printf("%s\n", rep);
    exit(0);
}

namespace EGOI_checker {
    #define rep(i, a, b) for(int i = a; i < (b); ++i)
    #define trav(a, x) for(auto& a : x)
    #define all(x) x.begin(), x.end()
    #define sz(x) (int)(x).size()
    typedef long long ll;
    typedef pair<int, int> pii;
    typedef vector<int> vi;

    const int NLIMBS = 2;

    struct Bitset {
        array<uint64_t, NLIMBS> vec;
        Bitset() { reset(); }
        void set() {
            memset(&vec[0], 0xff, sizeof(vec));
        }
        void reset() {
            memset(&vec[0], 0, sizeof(vec));
        }
        inline void set(size_t i, uint64_t bit) {
            uint64_t& limb = vec[i >> 6];
            i &= 63;
            limb &= ~((uint64_t)1 << i);
            limb |= bit << i;
        }
        int get(size_t i) const {
            uint64_t limb = vec[i >> 6];
            i &= 63;
            return (limb >> i) & 1;
        }
        void operator|=(const Bitset& other) {
            for (size_t i = 0; i < NLIMBS; i++)
                vec[i] |= other.vec[i];
        }
        bool operator==(const Bitset& other) const {
            return vec == other.vec;
        }
    };

    void transpose_slow(vector<Bitset>& out, const vector<Bitset>& in, int n) {
        rep(i,0,n) rep(j,0,n)
            out[i].set(j, in[j].get(i));
    }

    #ifdef __x86_64__
    // https://mischasan.wordpress.com/2011/10/03/the-full-sse2-bit-matrix-transpose-routine/
    // GPL licensed (we're not distributing this as a binary, so it's fine)
    #include <emmintrin.h>

    inline void sse_trans(uint8_t const *inp, uint8_t *out, int nrows, int ncols) {
        for (int rr = 0; rr <= nrows - 16; rr += 16) {
            for (int cc = 0; cc < ncols; cc += 8) {
                union { __m128i x; uint8_t b[16]; } tmp;
                for (int i = 0; i < 16; ++i)
                    tmp.b[i] = inp[ncols/8 * (rr + i) + cc/8];
                for (int i = 8; --i >= 0; tmp.x = _mm_slli_epi64(tmp.x, 1))
                    *(uint16_t*)&out[nrows/8 * (cc+i) + rr/8] = (uint16_t)_mm_movemask_epi8(tmp.x);
            }
        }
    }

    void transpose(vector<Bitset>& out, const vector<Bitset>& in, int n) {
        sse_trans((const uint8_t*)in.data(), (uint8_t*)out.data(), NLIMBS * 64, NLIMBS * 64);
    }

    #else
    // Not actually that slow, just 25% overall perf loss or so in the worst case
    void transpose(vector<Bitset>& out, const vector<Bitset>& in, int n) {
        transpose_slow(out, in, n);
    }
    #endif

    void test_transpose() {
        int n = NLIMBS * 64;
        vector<Bitset> a(n);
        vector<Bitset> b(n);
        vector<Bitset> c(n);
        rep(i,0,n) rep(j,0,n) a[i].set(j, (rand() >> 5) % 2);
        transpose(b, a, n);
        transpose_slow(c, b, n);
        // assert(a == c);
    }

    vector<pii> faster_dp(vector<vi> &graph, vector<vi> &color) {
        // Bitset version of fast_dp

        int n = sz(graph);
        int k = sz(color);
        // assert(n <= NLIMBS * 64);

        vector<Bitset> DP0(NLIMBS * 64);
        vector<Bitset> DP1(NLIMBS * 64);
        vector<Bitset> DP0tr(NLIMBS * 64);
        vector<Bitset> DP1tr(NLIMBS * 64);
        vector<vi> graph2 = graph;

        // This has no business being static, but placing it on the stack makes
        // GCC aware of its alignment, and then it tries to be smart with SIMD
        // which interferes with store forwarding or something, causing a 2x perf
        // penalty on AMD.
        static Bitset v;

        for (int t = k; t >= 0; t--) {
            if (t == k) {
                rep(i,0,n) {
                    DP0[i].set();
                }
                rep(i,0,n) {
                    DP0[i].set(i, 0);
                }
            } else {
                trav(x, graph2) x.clear();
                rep(i,0,n) {
                    for (int j : graph[i]) {
                        if (color[t][i] == color[t][j]) {
                            graph2[i].push_back(j);
                        }
                    }
                    if (graph2[i].empty()) graph2[i].push_back(i);
                }

                {
                    // flag = 1
                    rep(i,0,n) {
                        DP1[i].reset();
                    }
                    rep(i,0,n) trav(i2, graph2[i]) {
                        v = DP0[i2];
                        v.set(i2, 0);
                        v.set(i, 0);
                        DP1[i] |= v;
                    }

                    // flag = 0
                    rep(i,0,n) {
                        DP0tr[i].reset();
                    }

                    transpose(DP1tr, DP1, n);

                    rep(j,0,n) trav(j2, graph2[j]) {
                        v = DP1tr[j2];
                        v.set(j2, 0);
                        DP0tr[j] |= v;
                    }

                    transpose(DP0, DP0tr, n);

                    rep(i,0,n) trav(i2, graph2[i]) {
                        v = DP1tr[i2];
                        v.set(i2, 0);
                        v.set(i, 0);
                        DP0[i] |= v;
                    }
                }
            }
        }

        vector<pii> ans;
        rep(i,0,n) rep(j,i+1,n) {
            if (DP0[i].get(j)) ans.push_back({i, j});
        }
        sort(all(ans));
        return ans;
    }


    const int MAX_MOVES = 20000;
    const double FULL_SCORE = 600;
    const double BASE_SCORE = 0.17;

    void main() {
        int n,m;
        fscanf(fin, "%d%d", &n, &m);// judge_in >> n >> m;
        vector<vi> graph(n, vi());

        for(int c1 = 0; c1 < m; c1++){
            int a,b;
            fscanf(fin, "%d%d", &a, &b);// judge_in >> a >> b;
            graph[a].push_back(b);
            graph[b].push_back(a);
        }

        int moves;
        if (fscanf(fout, "%d", &moves) != 1) {// if(!(author_out >> moves)){
            quitf(0, "Could not read number of moves");
        }

        if(moves < 0 || moves > MAX_MOVES){
            quitf(0, "Number of moves out of bounds");
        }

        vector<vi> color;
        for(int t = 0; t < moves; t++){
            vi row;
            for(int c1 = 0; c1 < n; c1++){
                int c;
                if (fscanf(fout, "%d" ,&c) != 1) {// if(!(author_out >> c)){
                    quitf(0, "Could not read color");
                }
                if(c < 0 || c > n){
                    sprintf(buf, "Color out of bounds %d", c);
                    quitf(0, buf);
                }
                row.push_back(c);
            }
            color.push_back(row);
        }
        if (fscanf(fout, "%*s") != -1) {
            quitf(0, "trailing output, expected eof");
        }

        vector<pii> avoid = faster_dp(graph, color);
        if(sz(avoid) != 0){
            int x = avoid[0].first;
            int y = avoid[0].second;
            sprintf(buf, "If people start at %d and %d, then they can avoid each other", x, y);
            quitf(0, buf);
        }

        //double B = (MAX_MOVES * BASE_SCORE - FULL_SCORE) / (1.0 - BASE_SCORE);
        //double A = FULL_SCORE + B;

        double A = 2000.0;
        double B = 1900.0;
        double C = 5.0;

        double score = min(1.0, A / (double(moves) + B) + 1.0 / C);
        score = max(score, 0.0);
        quitf(score, "ok");// accept_with_score(score);
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    EGOI_checker::main();
    return 0;
}