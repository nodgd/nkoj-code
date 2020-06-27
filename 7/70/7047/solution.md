# 融侨初一期末欢乐赛 题解

## A. Leasier的数论

#### 题目大意

找最小的两个非负整数 $x$ 满足 $x^2\bmod p=n$ 。

#### 算法

暴力枚举 $x=0,1,2,\cdots$ 并验证就行了。  
如果 $x=0$ 满足条件，则 $n=0$ ，因此 $x=p$ 也满足条件；  
如果 $x>0$ 满足条件，因为 $x^2\bmod p=(p-x)^2\bmod p$ ，所以 $p-x$ 也符合条件。  
因此，如果有解，暴力枚举最多到 $x=0\sim p$ 就能找到两个解；  
如果枚举完 $x=0\sim p$ 都无解，那就真无解。  
时间复杂度 $O(p)$ ，记得要开 `long long` 。

核心部分参考代码：

```C++
long long x, n, p, k = 0;
scanf("%lld%lld", &n, &p);
for (x = 0; x <= p; x ++) {
    if (x * x % p == n) {
        printf("%d ", x);
        if (++ k == 2) {
            break;
        }
    }
}
if (k == 0) {
    printf("MeiYou");
}
```

<div STYLE="page-break-after: always;"></div>

## B. zangyeqian的图论

#### 题目大意

找规律，例如 $n=3$ 时是

```nodgd
########
#_#_#_#.
##__##..
#___#...
####....
#_#.....
##......
#.......
```

#### 算法 1

逐行找规律：  
如果将“#”看做 $1$ ，将另外两种字符看做 $0$ ，  
则下一行是上一行的前缀和 $\bmod 2$ 的结果 。  

核心部分参考代码：

```C++
int n, N, x[1024 + 5];
scanf("%d", &n);
N = pow(2, n);
for (int i = 0; i < N; i ++) {
    x[i] = 1;
}
for (int i = 0; i < N; i ++) {
    for (int j = 0; j < N; j ++) {
        if (j >= N - i) {
            printf(".");
        } else if (x[j]) {
            printf("#");
        } else {
            printf("_");
        }
        if (j > 0) {
            x[j] = (x[j] + x[j - 1]) % 2;
        }
    }
    printf("\n");
}
```

#### 算法 2

分块找规律：  
如果只看“#”字符， $n=k$ 时的图由三个 $n=k-1$ 时的图拼接起来。  
其他地方，如果被“#”包围就填“\_”，如果没有包围就填“.”。
所以递归分治就行了。

核心部分参考代码：

```C++
char s[1024 + 5][1024 + 5];
void solve(int n, int x, int y, char c) { //规模为n，左上角s[x][y]，变量c是右下角该填入的字符
    if (n == 0) {
        s[x][y] = '#';
    } else {
        int m = pow(2, n - 1);
        solve(n - 1, x, y, '_');        //左上被围，填'_'
        solve(n - 1, x + m, y, c);      //左下、右上是否被围取决于当前是否被围
        solve(n - 1, x, y + m, c);
        for (int i = 0; i < m; i ++) {  //右下区域填满
            for (int j = 0; j < m; j ++) {
                s[x + m + i][y + m + j] = c;
            }
        }
    }
}
```

<div STYLE="page-break-after: always;"></div>

## C. zhangzhou的刷题计划

#### 题目大意

有 $n$ 个题目编号，每次可以花费 $a$ 精力单独做一道题，也可以花费 $b$ 精力任选编号范围 $x\sim x+k$ 解决这里面的所有题，求最小花费多少精力。

#### 算法 1

首先肯定要把题目按编号排序。设题目的编号排序后是 $p_1,p_2,\cdots,p_n$ 。

动态规划：  
状态： $f[i]$ 表示做完前 $i$ 道题最少花费的精力。  
转移： 
$$
f[i]=\min\begin{cases}
f[i-1] + a\\
f[j-1] + b & 需要p_i-p_j\leq k
\end{cases}
$$
时间复杂度 $O(n^2)$ ，可以拿到50分，别忘了 $f$ 数组要开 `long long` 。  
但由于这次nodgd在造数据时~~偷工减料~~故意放水，亲测可以拿到100分。

核心部分参考代码：

```C++
for (int i = 1; i <= N; i ++) {
    f[i] = f[i - 1] + A;
    for (int j = i; j >= 1 && p[i] - p[j] <= K; j --) {
        f[i] = min(f[i], f[j - 1] + B);
    }
}
printf("%lld\n", f[N]);
```

#### 算法 2

在算法1的基础上，可以明显看出状态数组 $f[i]$ 应该是单调不降的。  
所以在计算 $f[i]\leftarrow f[j-1]+b$ 这种转移时，显然选择最小的 $j$ 就是最小的 $f[j-1]$ 。  
而当 $i$ 循环从 $1$ 到 $n$ 时，满足 $p_i-p_j\leq k$ 最小的 $j$ 也是从 $1$ 开始单调递增的。  
这种方法在单调队列习题中遇到过，俗称“滑动窗口”或者“双指针”。

利用这个方法，动态规划的时间复杂度降低到 $O(n)$ ，可以拿到100分。

核心部分参考代码：

```C++
for (int i = 1, j = 1; i <= N; i ++) {
    for (; p[i] - p[j] > K; j ++);    //虽然是二重循环，但总时间O(n)
    f[i] = min(f[i - 1] + A, f[j - 1] + B);
}
printf("%lld\n", f[N]);
```
如果想到了 $f[i]$ 数组的单调性，但没有意识到最优转移的 $j$ 的单调性  
也可以在 $p$ 数组中，二分查找 $p_j\geq p_i-k$ 的第一个 $j$ ，来代替。  
时间复杂度 $O(n\log n)$ 。

核心部分参考代码：

```C++
for (int i = 1; i <= N; i ++) {
    int j = lower_bound(p + 1, p + 1 + N, p[i] - K) - p;
    f[i] = min(f[i - 1] + A, f[j - 1] + B);
}
printf("%lld\n", f[N]);
```

<div STYLE="page-break-after: always;"></div>

## D. chenhao的棋

#### 题目大意

一个 $n\times n$ 的棋盘，每次可以翻转一个棋子和它公共边相邻的所有棋子。求将所有棋子翻成同色朝上的最小步数。

#### 算法 1

直接搜索。  
每个棋子可以翻或者不翻，总共有 $2^{n^2}$ 种情况。  
当 $n\leq 5$ 时，可以全部枚举出来，并判断是否全部棋子都同色。  

时间复杂度 $n^2\times 2^{n^2}$ ，可以得到 $50$ 分。

#### 算法 2

只搜索第一行每个棋子翻或者不翻。  
假如现在要把所有棋子都变成正面朝上：  
但第一行的棋子都不能操作了，所以只能靠翻转第二行的棋子将第一行的棋子变成正面朝上。  
同理，第二行的不能操作了，只能靠翻转第三行棋子来将第二行的棋子变成正面朝上。  
以此类推，依靠翻转最后一行的棋子来使倒数第二行正面朝上。  
这时，检查最后一行是否全都正面朝上。如果满足条件则用当前这套操作的步数更新答案。  
时间复杂度 $O(n^2\times 2^n)$ ，可以得到 $100$ 分。

核心部分参考代码：

```C++
int N, ans;
char a[15][15], b[15][15];
//a数组用来搜索，b数组用来逐行操作计算答案。

void opt(char c[15][15], int x, int y) {  //一次翻转操作
    c[x][y] = 'B' + 'G' - c[x][y];
    if (x > 1) c[x - 1][y] = 'B' + 'G' - c[x - 1][y];
    if (x < N) c[x + 1][y] = 'B' + 'G' - c[x + 1][y];
    if (y > 1) c[x][y - 1] = 'B' + 'G' - c[x][y - 1];
    if (y < N) c[x][y + 1] = 'B' + 'G' - c[x][y + 1];
}

void run(int tar, int k) {//将所有棋子翻到tar朝上
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {//先把数组复制一份
            b[i][j] = a[i][j];
        }
    }
    for (int i = 2; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {//逐行操作
            if (b[i - 1][j] != tar) {
                k ++;
                opt(b, i, j);
            }
        }
    }
    for (int j = 1; j <= N; j ++) {//检查最后一行
        if (b[N][j] != tar) {
            k = 1e9;
        }
    }
    ans = ans > k ? k : ans;
}

void dfs(int i, int k) {   //正在考虑a[1][i]，已经操作k次
    if (i > N) {
        run('B', k);
        run('G', k);
        return;
    }
    dfs(i + 1, k);
    opt(a, 1, i);
    dfs(i + 1, k + 1);
    opt(a, 1, i);
}
```

<div STYLE="page-break-after: always;"></div>

## E. huangcaiyu的队列

#### 题目大意

给两个整数序列 $a_1,\cdots,a_n,\quad b_1,\cdots,b_m$，计算最长公共合唱队形的长度。

#### 算法

动态规划  
合唱队形是先递增后递减，公共合唱队形有点类似于最长上升公共子序列。  
套用最长上升公共子序列的方法：  
状态： $f[i][j]$ 表示 $a[1\cdots i]$ 和 $b[1\cdots j$ 的，必须以 $b_j$ 结尾的，最长上升公共子序列长度。  
转移：
$$
f[i][j]=\left\{\begin{align}
当a_i\neq b_j &&& f[i-1][j]\\
当a_i=b_j &&& 1+\max_{1\leq k\leq i-1} f[i-1][k]
\end{align}\right.
$$

当然除了从左到右计算一次以外，还要从右到左计算一次：  
状态： $g[i][j]$ 表示 $a[i\cdots n$ 和 $b[j\cdots m]$ 的，必须以 $b_j$ 开头的，最长下降公共子序列长度。  
转移：
$$
g[i][j]=\left\{\begin{align}
当a_i\neq b_j &&& g[i+1][j]\\
当a_i=b_j &&& 1+\max_{1\leq k\leq i-1} g[i+1][k]
\end{align}\right.
$$

最后如何统计答案呢？  
枚举合唱队形中间最高的人 $a_i,b_j(a_i=b_j)$ ，最长合唱队形的长度为 $f[i][j]+g[i][j]-1$ 。  
全部枚举一遍，记录最大的答案即可。  
总时间复杂度 $O(nm)$ 。

核心部分参考代码：

```C++
for (int i = 1; i <= N; i ++) {
    int mf = 0;
    for (int j = 1; j <= M; j ++) {
        f[i][j] = f[i - 1][j];
        if (a[i] == b[j]) {
            f[i][j] = mf + 1;
        } else if (a[i] > b[j]) {
            mf = max(mf, f[i - 1][j]);
        }
    }
}
for (int i = N; i >= 1; i --) {
    int mg = 0;
    for (int j = M; j >= 1; j --) {
        g[i][j] = g[i + 1][j];
        if (a[i] == b[j]) {
            g[i][j] = mg + 1;
        } else if (a[i] > b[j]) {
            mg = max(mg, g[i + 1][j]);
        }
    }
}
for (int i = 1; i <= N; i ++) {
    for (int j = 1; j <= M; j ++) {
        if (a[i] == b[j]) {
            ans = max(ans, f[i][j] + g[i][j] - 1);
        }
    }
}
printf("%d\n", ans);
```
