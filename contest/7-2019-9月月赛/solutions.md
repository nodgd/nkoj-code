# 玖月的争霸赛·解析

### A. nodgd弹钢琴

- 钢琴共有88个键，所以$k$的范围应该是$1\sim88$，否则没有这个键
- 周期是12，根据观察，$k\%12$的值为$0,2,5,7,10$时是黑键，其他是白键。
- 程序核心部分：

```C++
if (k < 1 || k > 88) {
    cout << "meiyou" << endl;
} else if (k % 12 == 2 || k % 12 == 5 || k % 12 == 7 || k % 12 == 10 || k % 12 == 0) {
    cout << "black" << endl;
} else {
    cout << "white" << endl;
}
```

### B. nodgd下国际象棋

- 在$(x,y)$的兵走到终点线需要$8-y$步
- 读入所有的兵，记下$8-y$最小的一次的值
- 程序核心部分：

```C++
int n, x, y, ans = 999;
cin >> n;
for (int i = 1; i <= n; i ++) {
    cin >> x >> y;
    if (ans > 8 - y) {
        ans = 8 - y;
    }
}
cout << ans << endl;
```

### C. nodgd看小说

- 按照题目输入的格式，将读到的数据相加即可。
- 程序核心部分：

```C++
int ans = 0;
cin >> n;
for (int i = 1; i <= n; i ++) {
    cin >> m;
    for (int j = 1; j <= m; j ++) {
        cin >> p;
        for (int k = 1; k <= p; k ++) {
            cin >> x;
            ans += x;
        }
    }
}
cout << ans << end;
```

### D. nodgd临摹

- 将大师的$a_1,\dots,a_n$存入数组中
- 每读入一次nodgd的临摹，就计算并输出结果
- 绝对值用if语句或者abs函数都行
- 程序核心部分

```C++
cin >> n;
for (int i = 1; i <= n; i ++) {
    cin >> a[i];
}
cin >> m;
for (int j = 1; j <= m; j ++) {
    ans = 0;
    for (int i = 1; i <= n; i ++) {
        cin >> b;
        if (a[i] < b) {
            ans += b - a[i];
        } else {
            ans += a[i] - b;
        }
    }
    cout << ans << endl;
}
```

### E. nodgd打饭

- 第$i$个人开始吃饭的时刻，等于包括自己在内前面所有人打饭时间的总和$a_1+\dots+a_i$，用一个变量存储这个数值
- 这样可以算出每个人吃完饭的时间，记录下时间最久的一个。
- 程序核心部分

```C++
int A = 0, ans = 0;
cin >> n;
for (int i = 1; i <= n; i ++) {
    cin >> a >> b;
    A += a;
    if (ans < A + b) {
        ans = A + b;
    }
}
cout << ans << endl;
```

### F. nodgd喝饮料

- 如果没喝过的都是喜欢的，愉悦值达到最大值$Max=a-3b+c$
- 如果没喝过的都是不喜欢的，愉悦值达到最小值$Min=a-3b-3c$
- 如果$Min>0$或者$Max<0$，则愉悦值一定是正数或负数
- 如果$Max=Min=0$，则愉悦值一定是$0$
- 其他情况下愉悦值不确定正负性
- 程序核心部分

```C++
if (a - b * 3 - c * 3 > 0) {
    cout << "+" << endl;
} else if (a - b * 3 + c < 0) {
    cout << "-" << endl;
} else if (c == 0 && a - b * 3 == 0) {
    cout << "0" << endl;
} else {
    cout << "?" << endl;
}
```

### G. nodgd贴标语

- 标语的第$1$和第$n$个字要满足$|x_1-x_n|+|y_1-y_n|\geq n-1$
- 边长为$m$的屏幕，对角定点显示的两个字$|x_{左上}-x_{右下}|+|y_{左上}-y_{右下}|=2m-2$
- 所以$2m-2\geq n-1$，于是$m\geq n/2 + 1$
- 当$m=n/2+1$时，将标语文字按照从左上到右下的顺序依次显示，符合条件。
- 所以$m$最小值是$n/2+1$，且方案很容易构造。
- 程序核心部分

```C++
m = n / 2 + 1;
cout << m << endl;
for (int i = 1; i <= m; i ++) {
    cout << i << " " << 1 << endl;
}
for (int i = m + 1; i <= n; i ++) {
    cout << m << " " << i - m + 1 << endl;
}
```

### H. nodgd数数

- 直接每次n/=k或者n\-\-会很慢，最坏情况下时间复杂度为$O(n)$
- 如果将连续的n\-\-合并为一次操作，从$n$跳到$n$以内$k$最大的倍数，可以用n\-=n%k来计算。
- 每次n\-=n%k之后，下一次都是n/=k，时间复杂度$O(\log_k n)$
- 程序核心部分

```C++
long long ans = 0;
while (n > 0) {
    ans += n % k + 1;
    n /= k;
}
```

### I. nodgd唱

- 最短路计数问题，可以用Dijkstra解决
- 如果坚持要用SPFA，可以先用SPFA算出起点到每个点的距离，将所有点按距离排序后，再计算最短路的数量，本质上和Dijkstra相同。
- 时间复杂度$O(m\log m)$
- 注意细节，程序就不放了

### J. nodgd跳

- 三维情况比较复杂，先考虑一维情况：
  - 有$n$个坐标$x_1,\dots,x_n$，如果相差不超过$f$则可以跳过去
- 显然先排序，然后考虑相邻的两个坐标$x_i,x_{i+1}$的差值是否超过$f$，用并查集合并
- 三维情况也一样，分别对每个坐标都进行一次排序，
- 排序之后，考虑相邻两个坐标能否跳过去，用并查集合并
- 最后，枚举并查集的集合，节点数量为$m$的集合使答案增加$m(m-1)/2$
- 时间复杂度$O(n\log n)$，程序也不放了

### K. nodgd Rap

- DP：$f[i]$表示省略前$i$个字的最小违和感，写出状态转移：

$$
f[i]=\min\begin{cases}
f[i-1]+a[i]\\
f[i-2]+b[i-1]\\
\end{cases}
$$

- 答案不超过$\frac{n}{2}\times\max b_i\leq1.5\times10^{19}$，用unsigned long long类型可以通过。
- 时间复杂度$O(n)$，程序仍然不放

### L. 奶牛的邻居

- 曼哈顿距离$|x_1-x_2|+|y_1-y_2|\leq C$的范围在平面直角坐标系中是一个斜$45^\circ$的正方形

- 一种经典的转化方式：令$x'=x+y,y'=x-y\texttt{或者}y-x$，来处理曼哈顿距离

- 它有两种理解方式：

  - 一种是将曼哈顿距离的绝对值展开

  $$
  \begin{align}
  &|x_1-x_2|+|y_1-y_2|\\
  =&\max(|x_1+y_1-x_2-y_2|,|x_1-y_1-x_2+y_2|)
  \end{align}
  $$
  - 另一种是将坐标系顺时针旋转$\alpha$角度

  $$
  \begin{cases}
  x'=x\cos\alpha+y\sin\alpha\\
  y'=-x\sin\alpha+y\cos\alpha\\
  \end{cases}
  $$

  - 当$\alpha=45^\circ$，再将坐标放大$\sqrt{2}$倍，就是
    $$
    \begin{cases}
    x'=x+y\\
    y'=y-x\\
    \end{cases}
    $$

- 现在要找出$\max(|x'_1-x'_2|,|y'_1-y'_2|)\leq C$的所有点对

  - 与另外一道题$\min(|x_i-x_j|,|y_i-y_j|)$有一定的相似性！

- 首先按$x'_i$递增排序，那么枚举到$i$时，$x'_i-C\leq x'_j\leq x'_i$的点$j$是连续的一段；

- 当$x'_i$增大时，是个典型的滑动窗口，现在只要找到窗口中与$y'_i$最接近的$y'_j$，检查它们与$y'_i$的差是否超过$C$

- 将窗口内的点放进一个set中，set以$y'$作为关键字，支持前驱/后继的查询

- 程序核心部分：

```C++
set<pair<int, int>> s;
set<pair<int, int>>::iterator it;
for (int i = 1, j = 1; i <= N; i ++) {
    for (; j <= N && a[j].first < a[i].first - C; j ++) {
        s.erase(make_pair(a[j].second, j));
    }
    s.insert(make_pair(a[i].second, i));
    it = s.find(make_pair(a[i].second, i));
    if (++ it != s.end() && it->first <= a[i].second + C) {
        merge(i, it->second);
    }
    if (-- it != s.begin() && (-- it)->first >= a[i].second - C) {
        merge(i, it->second);
    }
}
```