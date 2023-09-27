# [CF1864H] Asterism Stream

3s,256MB

#### 题目描述

变量 $ x $ 初值为 $ 1 $ ，每次操作 $ +1 $ 或者 $ \times 2 $ ，两种操作概率相等。

给定整数 $ n $ ，求期望多少次操作可以使 $ x $ 的值不小于 $ n $ ，答案 $ \bmod 998\ 244\ 353 $ 。

#### 输入格式

第一行一个整数 $ T $ ，表示数据组数。

接下来 $ T $ 行，每行一个整数 $ n $ 。

#### 输出格式

每组数据输出一行，一个整数答案。

#### 样例解释

第一组数据 $ n=1 $ ，无需进行任何操作，所以答案是 $ 0 $ 。

第二组数据 $ n=4 $ ，有以下几种可能：

- $ 1\stackrel{+1}{\longrightarrow}2\stackrel{+1}{\longrightarrow}3\stackrel{+1}{\longrightarrow}4 $ ，概率为 $ \frac18 $ ；
- $ 1\stackrel{\times 2}{\longrightarrow}2\stackrel{+1}{\longrightarrow}3\stackrel{+1}{\longrightarrow}4 $ ，概率为 $ \frac18 $ ；
- $  $ ，概率为 $ \frac18 $ ；
- $ 1\stackrel{\times 2}{\longrightarrow}2\stackrel{+1}{\longrightarrow}3\stackrel{\times 2}{\longrightarrow}6 $ ，概率为 $ \frac18 $ ；
- $ 1\stackrel{\times 2}{\longrightarrow}2\stackrel{+1}{\longrightarrow}3\stackrel{\times 2}{\longrightarrow}6 $ ，概率为 $ \frac18 $ ；
- $ 1\stackrel{+1}{\longrightarrow}2\stackrel{\times 2}{\longrightarrow}4 $ ，概率为 $ \frac14 $ ；
- $ 1\stackrel{\times 2}{\longrightarrow}2\stackrel{\times 2}{\longrightarrow}4 $ ，概率为 $ \frac14 $ ；

所以期望步数为 $ 4 \cdot \left(3 \cdot \frac{1}{8}\right) + 2 \cdot \left(2 \cdot \frac{1}{4} \right) =\frac{5}{2} \equiv 499122179 \pmod{998244353} $ 。

第三组数据，答案为 $ \frac{137}{32}\equiv 717488133\pmod{998244353} $ 。

第四组数据，答案为 $ \frac{24977}{4096} \equiv 900515847 \pmod{998244353} $ 。

#### 数据范围

$ 1\leq T\leq 100 $  
$ 1\leq n\leq 10^{18} $  












