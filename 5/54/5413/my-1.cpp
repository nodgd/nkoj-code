#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long i64;
typedef unsigned long long u64;
typedef __int128_t i128;
typedef __uint128_t u128;

const int MAX_BASE_PRIME = 2048;
const int MAX_BASE = 309 + 5;
const int BIG_PRIME = 10000;

vector<u64> base_prime;//2048以内的素数作为基素数
vector<u64> base_inv;//基素数模2^64的逆元
vector<u64> base_log;//基素数的离散对数
u64 log_table[BIG_PRIME + 5];//对小素数使用打表法算离散对数
u64 now_p;//当前的预处理是针对哪个素数
u64 now_phi_phi_p;//phi(phi(now_p))
u64 now_g;//now_p的一个原根

/*
 *  0到2 ^ 63 - 1随机数
 */
inline u64 rand64() {
#ifndef WIN32
    const int r = 3;
    const int o = 30;
#else
    const int r = 5;
    const int o = 14;
#endif
    u64 x = 0;
    for (int i = 0; i < r; i ++) {
        x = x << o ^ rand();
    }
    if ((i64)x < 0) {
        x = ~x;
    }
    return x;
}

/*
 *  a * b % p
 */
inline u64 multi_mod(u64 a, u64 b, u64 p) {
    return (u128)a * b % p;
}
inline u64 multi_mod_2(u64 a, u64 b, u64 p) {
    u64 c = 0;
    a %= p;
    while (b) {
        if (b & 1) {
            c += a;
            c -= c >= p ? p : 0;
        }
        a <<= 1;
        a -= a >= p ? p : 0;
        b >>= 1;
    }
    return c;
}

/*
 *  a ^ b % p
 */
inline u64 power_mod(u64 a, u64 b, u64 p) {
    u64 c = 1;
    while (b) {
        if (b & 1) {
            c = multi_mod(c, a, p);
        }
        a = multi_mod(a, a, p);
        b >>= 1;
    }
    return c;
}

/*
 *  扩展欧几里德求逆元
 */
inline u64 exgcd_multi_inv(u64 a, u64 n) {
    u64 b = n;
    u64 x = 1;
    u64 y = 0;
    while (b) {
        x -= a / b * y;
        swap(x, y);
        a %= b;
        swap(a, b);
    }
    return (x + n) % n;
}

/*
 *  最大公约数
 */
inline u64 gcd(u64 a, u64 b) {
    u64 c;
    while (b) {
        c = a % b;
        a = b;
        b = c;
    }
    return a;
}

/*
 *  素性检测
 */
bool miller_rabin(u64 p) {
    static const vector<u64> mr_base = {2, 3, 5, 7, 11};
    if (p <= 6) {
        return p == 2 || p == 3 || p == 5;
    }
    int pb = __builtin_ctzll(p - 1);
    u64 pa = p - 1 >> pb;
    for (auto b: mr_base) {
        if (b >= p) {
            return true;
        }
        u64 t = power_mod(b, pa, p);
        for (int i = 1; i <= pb && t != 1; i ++) {
            u64 nt = multi_mod(t, t, p);
            if (nt == 1 && t != p - 1) {
                return false;
            }
            t = nt;
        }
        if (t != 1) {
            return false;
        }
    }
    return true;
}

/*
 *  分解质因数
 */
vector<u64> pollard_rho(u64 n) {
    if (n == 1) {
        return {};
    } if (miller_rabin(n)) {
        return {n};
    }
    u64 p = 1;
    while (p == 1) {
        u64 a = rand64() % n;
        auto f = [&] (u64 x) {
            x = multi_mod(x, x, n) + a;
            x -= x >= n ? n : 0;
            return x;
        };
        u64 x1 = rand64() % n;
        u64 x2 = f(x1);
        while (x1 != x2) {
            u64 d = x1 > x2 ? x1 - x2 : x2 - x1;
            d = gcd(d, n);
            if (d != 1) {
                p = d;
                break;
            }
            x1 = f(x1);
            x2 = f(f(x2));
        }
    }
    vector<u64> res1 = pollard_rho(p);
    vector<u64> res2 = pollard_rho(n / p);
    res1.insert(res1.end(), res2.begin(), res2.end());
    return res1;
}

/*
 *  计算任意正整数n的最小原根
 */
u64 primitive_root(u64 n) {
    if (n == 1 || n == 2) {
        return 1;
    } else if (n == 4) {
        return 3;
    }
    vector<u64> pd = pollard_rho(n);
    sort(pd.begin(), pd.end());
    if (pd[0] == 2 && pd[1] != pd.back()) {
        return 0;
    } else if (pd[0] != pd.back()) {
        return 0;
    }
    u64 phi_n = 1;
    for (int i = 0; i < pd.size(); i ++) {
        phi_n *= i == 0 || pd[i - 1] != pd[i] ? pd[i] - 1 : pd[i];
    }
    pd = pollard_rho(phi_n);
    sort(pd.begin(), pd.end());
    u64 phi_phi_n = 1;
    for (int i = 0; i < pd.size(); i ++) {
        phi_phi_n *= i == 0 || pd[i - 1] != pd[i] ? pd[i] - 1 : pd[i];
    }
    if (n == now_p) {
        now_phi_phi_p = phi_phi_n;
    }
    for (u64 g = 2; ; g ++) {
        bool flag = true;
        for (int i = 0; i < pd.size() && flag; i ++) {
            if (i == 0 || pd[i - 1] != pd[i]) {
                flag = power_mod(g, phi_n / pd[i], n) != 1;
            }
        }
        if (flag) {
            return g;
        }
    }
    return 0;
}

/*
 *  预处理基素数和它们mod 2 ^ 64的逆元
 */
void init_base_prime() {
    //筛2048以内的素数
    static bool not_prime[MAX_BASE_PRIME];
    for (int i = 2; i < MAX_BASE_PRIME; i ++) {
        if (!not_prime[i]) {
            base_prime.push_back(i);
        }
        for (int j = 0, t; j < (int)base_prime.size() && (t = i * base_prime[j]) < MAX_BASE_PRIME; j ++) {
            not_prime[t] = true;
            if (i % base_prime[j] == 0) {
                break;
            }
        }
    }
    //算逆元
    base_inv.push_back(0);
    for (int i = 1; i < (int)base_prime.size(); i ++) {
        u64 a = base_prime[i];
        u64 c = 1;
        for (int j = 1; j <= 63; j ++) {
            c *= a;
            a *= a;
        }
        base_inv.push_back(c);
    }
}

/*
 *  打表1到p - 1每个数的离散对数
 */
void init_log_table(u64 p) {
    now_p = p;
    u64 g = primitive_root(p);
    now_g = g;
    log_table[1] = 0;
    for (u64 i = 1, x = g; x != 1; i ++, x = multi_mod(x, g, p)) {
        log_table[x] = i;
    }
}

/*
 *  如果n只包含基素数，将每个基素数的幂次写入mat数组中，并返回true，否则返回false
 */
bool base_prime_division(u64 n, u64* mat) {
    int B = base_prime.size();
    //粗略判断是否只包含2048以内素数
    int mat0 = __builtin_ctzll(n);
    u64 tmp_n = n >> mat0;
    for (int j = 1; j < B && n > 1; j ++) {
        while (tmp_n * base_inv[j] < n) {
            tmp_n *= base_inv[j];
        }
        //随缘剪枝
        if (j == 10 && tmp_n > 1e15) {
            return false;
        }
        if (j == 30 && tmp_n > 1e13) {
            return false;
        }
    }
    if (tmp_n != 1) {
        return false;
    }
    //正式分解质因数
    memset(mat, 0, sizeof(u64) * B);
    mat[0] = mat0;
    tmp_n = n >> mat0;
    for (int j = 1; j < B && n > 1; j ++) {
        mat[j] = 0;
        if (tmp_n * base_inv[j] < n) {
            while (tmp_n > 1 && tmp_n % base_prime[j] == 0) {
                mat[j] ++;
                tmp_n *= base_inv[j];
            }
            if (mat[j] == 0) {
                return false;
            }
        }
    }
    return tmp_n == 1;
}

/*
 *  用高斯消元的方式计算每个基素数的离散对数
 */
void init_base_log(u64 p) {
    static u64 mat[MAX_BASE][MAX_BASE];//高斯消元的矩阵
    static u64 mat_main[MAX_BASE];//记每行的主元是那一列
    static bool vis[MAX_BASE];//每列是否已经当过主元
    memset(vis, 0, sizeof(vis));
    now_p = p;
    u64 g = primitive_root(p);
    now_g = g;
    u64 phi_phi_p = now_phi_phi_p;
    int B = base_prime.size();
    //生成高斯消元的矩阵，共B行，保证mod p-1意义下有唯一解
    for (int i = 0; i < B; ) {
        u64* mat_i = mat[i];
        int ii;
        for (ii = 0; ii < B; ii ++) {
            if (!vis[ii]) {
                break;
            }
        }
        //生成第i行，让base_prime[ii]的幂次随机，避免线性相关
        u64 x = rand64() % (p - 1);
        x += x < 64 ? 64 : 0;
        u64 X = power_mod(g, x, p);
        u64 Xz = X;
        u64 y;
        do {
            y = rand64() % (p - 1);
            y += y < 64 ? 64 : 0;
        } while (gcd(y, p - 1) != 1);
        u64 Y = power_mod(base_prime[ii], y, p);
        //对g ^ (x * z) * p[ii] ^ y用基素数分解质因数
        bool flag = false;
        for (u64 z = 1; z < p - 1; z ++) {
            u64 XY = multi_mod(Xz, Y, p);
            if (base_prime_division(XY, mat_i)) {
                mat_i[ii] += p - 1 - y;
                mat_i[ii] -= mat_i[ii] >= p - 1 ? p - 1 : 0;
                mat_i[B] = multi_mod(x, z, p - 1);
                flag = true;
                break;
            }
            Xz = multi_mod(Xz, X, p);
        }
        if (!flag) {
            continue;
        }
        //用前面的行对第i行高斯消元
        for (int j = 0; j < i; j ++) {
            u64* mat_j = mat[j];
            int jj = mat_main[j];
            u64 scale = mat_i[jj];
            for (int k = 0; scale && k <= B; k ++) {
                mat_i[k] += p - 1 - multi_mod(mat_j[k], scale, p - 1);
                mat_i[k] -= mat_i[k] >= p - 1 ? p - 1 : 0;
            }
        }
        //检查第i行有哪一列可以做主元
        for (ii = 0; ii < B; ii ++) {
            if (!vis[ii] && gcd(p - 1, mat_i[ii]) == 1) {
                break;
            }
        }
        if (ii >= B) {
            continue;
        }
        mat_main[i] = ii;
        vis[ii] = true;
        //主元列系数归一
        u64 scale = power_mod(mat_i[ii], phi_phi_p - 1, p - 1);
        for (int k = 0; k <= B; k ++) {
            mat_i[k] = multi_mod(mat_i[k], scale, p - 1);
        }
        i ++;
    }
    //彻底高斯消元，算出每个基素数的离散对数
    base_log.resize(B);
    for (int i = B - 1; i >= 0; i --) {
        int ii = mat_main[i];
        u64 logpii = mat[i][B];
        base_log[ii] = logpii;
        for (int j = i - 1; j >= 0; j --) {
            u64 scale = mat[j][ii];
            mat[j][B] += p - 1 - multi_mod(mat[j][ii], logpii, p - 1);
            mat[j][B] -= mat[j][B] >= p - 1 ? p - 1 : 0;
            mat[j][ii] = 0;
        }
    }
}

/*
 *  计算a对原根g的离散对数
 */
u64 discrete_logarithm(u64 a) {
    u64 p = now_p;
    u64 g = now_g;
    if (p < BIG_PRIME) {
        return log_table[a];
    }
    static u64 mat[MAX_BASE];
    int B = base_prime.size();
    bool flag = false;
    while (!flag) {
        u64 x = rand64() % (p - 1);
        x += x < 64 ? 64 : 0;
        u64 X = power_mod(g, x, p);
        u64 Xz = X;
        for (u64 y = 1; y < p - 1; y ++) {
            if (base_prime_division(multi_mod(a, Xz, p), mat)) {
                mat[B] = multi_mod(x, p - 1 - y, p - 1);
                flag = true;
                break;
            }
            Xz = multi_mod(Xz, X, p);
        }
    }
    u64 res = mat[B];
    for (int i = 0; i < B; i ++) {
        res += multi_mod(mat[i], base_log[i], p - 1);
        res -= res >= p - 1 ? p - 1 : 0;
    }
    return res;
}

int main() {
    srand(12345);
    init_base_prime();
    int T;
    u64 p;
    scanf("%d%llu", &T, &p);
    if (p < BIG_PRIME) {
        init_log_table(p);
    } else {
        init_base_log(p);
    }
    for (int i = 1; i <= T; i ++) {
        u64 a, b;
        scanf("%llu%llu", &a, &b);
        a = discrete_logarithm(a);
        b = discrete_logarithm(b);
        u64 d = gcd(a, p - 1);
        if (b % d) {
            printf("-1\n");
        } else {
            a /= d;
            b /= d;
            u64 c = (p - 1) / d;
            a = exgcd_multi_inv(a, c);
            a = multi_mod(a, b, c);
            printf("%llu\n", a);
        }
    }
    return 0;
}