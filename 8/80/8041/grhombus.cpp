#include <bits/stdc++.h>

#define fopen LilyWhite
void fopen(const char *s) {
    static char filename[32];
    sprintf(filename, "%s.in", s);
    freopen(filename, "r", stdin);
    sprintf(filename, "%s.out", s);
    freopen(filename, "w", stdout);
}

typedef unsigned int u32;
typedef long long ll;
typedef unsigned long long u64;

#define Please return
#define AC 0
#define cin Mizuhashi
#define cout Parsee
#define endl '\n'

class Reader{
	private:
	    static const int BUF_SIZE = 1 << 22;
	    char BUF_R[BUF_SIZE], *csy1, *csy2;
	    #ifndef _NATIVE_RUNNING
		    #define GC (csy1 == csy2 && (csy2 = (csy1 = BUF_R) + fread(BUF_R, 1, BUF_SIZE, stdin), csy1 == csy2) ? EOF : *csy1 ++)
		#else
		    char cur;
		    #define GC (cur = getchar())
		#endif
	    #define IL inline
		
    public:
        IL bool eof() {
            #ifndef _NATIVE_RUNNING
                return csy1 == csy2 && (csy2 = (csy1 = BUF_R) + fread(BUF_R, 1, BUF_SIZE, stdin), csy1 == csy2);
            #else
                return cur == EOF;
            #endif
        }
        template <class Ty>
        IL Reader& operator >> (Ty &t) {
            int u = 0;
            char c = GC;
	    	for (t = 0; c < 48 || c > 57; c = GC)
                if (c == EOF) break;
                else if (c == '-') u = 1;
	    	for ( ; c > 47 && c < 58; c = GC) t = (t << 1) + (t << 3) + (c ^ 48);
	    	t = u ? -t : t; return *this;
        }
    	IL Reader& operator >> (double &t) {
            int tmp, u = 0; char c = GC;
	    	for (tmp = 0; c < 48 || c > 57; c = GC)
                if (c == EOF) break;
                else if (c == '-') u = 1;
	    	for ( ; c > 47 && c < 58; c = GC) tmp = (tmp << 1) + (tmp << 3) + (c ^ 48);
	    	t = (tmp = u ? -tmp : tmp);
    	    if (c == '.') {
    	        double x = 1;
    	        for (c = GC; c > 47 && c < 58; c = GC) t += (x /= 10) * (c ^ 48);
    	    }
    	    return *this;
    	}
    	IL Reader& operator >> (char *s) {
			char c = GC;
			for (*s = 0; c < 33; c = GC) if (c == EOF) return *this;
			for ( ; c > 32; c = GC) *s ++ = c;
			*s = 0; return *this;
		}
}cin;
class Writer{
	private:
	    static const int BUF_SIZE = 1 << 22;
	    char BUF_W[BUF_SIZE], *csy;
	    #define IL inline
		inline void WC(const char c) {
			if (csy - BUF_W == BUF_SIZE) fwrite(BUF_W, 1, BUF_SIZE, stdout), csy = BUF_W;
			*csy ++ = c;
		}
	
	public:
		Writer() : csy(BUF_W) {}
		~ Writer() {fwrite(BUF_W, 1, csy - BUF_W, stdout);}
		IL void flush() {fwrite(BUF_W, 1, csy - BUF_W, stdout); csy = BUF_W;}
		template <class Ty>
		IL Writer& operator << (Ty x) {
		    static int sta[32], top;
			if (x < 0) {
				WC('-');
                do sta[top ++] = - (x % 10); while (x /= 10);
			}else do sta[top ++] = x % 10; while (x /= 10);
			while (top) WC(sta[-- top] ^ 48);
			return *this;
		}
		IL Writer& operator << (const char &c) {WC(c); return *this;}
		IL Writer& operator << (const char *s) {while (*s) WC(*s ++); return *this;}
}cout;

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 1 << 22;
const int BS = 233;

int N, M, Q, s, a[MAX_N];
vector <int> dvs[MAX_N];
struct Node{
    int op, l, r, x, bl, idx;
    
    Node () {}
    Node (int a, int b, int c, int d, int e)
        : op(a), l(b), r(c), x(d), bl((b - 1) / BS), idx(e) {}
    
    inline bool operator < (const Node &comp) const {
        return bl < comp.bl || (bl == comp.bl && ((bl & 1) ^ (r < comp.r)));
    }
}q[MAX_N];
int cnt[MAX_N], ans[MAX_N];

namespace P_S_T{
    bool query(int op, int l, int r, int x) {
        if (op == 1) {
            for (int i = x; i <= M; i ++)
                if (cnt[i] && cnt[i - x]) return true;
            return false;
        }
        for (int i = 0; i <= x; i ++)
            if (cnt[i] && cnt[x - i]) return true;
        return false;
    }
}

void add(int i) {
    cnt[a[i]] ++;
}

void sub(int i) {
    cnt[a[i]] --;
}

bool query(int op, int l, int r, int x) {
    if (op < 3 && ((x <= 100 && M <= 100) || x <= r - l + 1)) return P_S_T :: query(op, l, r, x);
    if (op != 3) {
        if (op != 4) {
            for (int j = l; j <= r; j ++) {
                if (op == 1) {
                    if (a[j] >= x && cnt[a[j] - x]) return true;
                }else if (a[j] <= x && cnt[x - a[j]]) return true;
            }
            return false;
        }
        if (!x) {
            if (!cnt[0] || cnt[0] == r - l + 1) return false;
            return true;
        }
        for (int i = 1; i * x <= M; i ++)
            if (cnt[i] && cnt[i * x]) return true;
        return false;
    }
    for (vector <int> :: iterator it = dvs[x].begin(); it != dvs[x].end(); it ++)
        if (cnt[*it] && cnt[x / (*it)]) return true;
    return false;
}

void mo() {
    sort(q + 1, q + Q + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= Q; i ++) {
        int ql = q[i].l, qr = q[i].r;
        while (r < qr) add(++ r);
        while (ql < l) add(-- l);
        while (l < ql) sub(l ++);
        while (qr < r) sub(r --);
        ans[q[i].idx] = query(q[i].op, ql, qr, q[i].x);
    }
    for (int i = 1; i <= Q; i ++)
        if (ans[i]) cout << "TAK\n";
        else cout << "NIE\n";
}

int main() {
    //fopen("codechef");
    
    cin >> N >> Q;
    for (int i = 1; i <= N; i ++) {
        cin >> a[i];
        M = max(M, a[i]);
    }
    int T = 0;
    for (int i = 1; i <= Q; i ++) {
        int op, l, r, x;
        cin >> op >> l >> r >> x;
        q[i] = Node(op, l, r, x, i);
        T = max(T, x);
    }
    for (int i = 1; i * i <= T; i ++)
        for (int j = i; j <= T; j += i)
            if (i * i <= j) dvs[j].push_back(i);
    mo();
    
    return 0;
}
