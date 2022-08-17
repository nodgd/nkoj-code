# Inversions Retrieval

![](https://www.codechef.com/submit/INVRET)

#### 题目描述

一个序列 $ F $ ，初始长度为 $ N $ ，且 $ F_0,F_1,\cdots,F_{N-1} $ 是 $ 0\sim N-1 $ 的排列。

你不知道序列的内容，但可以对序列进行很多次操作，每次操作都会在序列末尾添加一个数，你的目标是计算原序列的逆序对数量。

假设当前的序列长度为 $ k $ ，即 $ F=[F_0,F_1,\cdots,F_{k-1}] $ ，你可以进行的操作有：

- $ \texttt{put}\quad i $ ：将 $ i $ 添加到序列末尾。
- $ \texttt{compose}\quad i $ ：将 $ F_{F_i} $ 添加到序列末尾。你要保证 $ 0\leq i\lt k $ ， $ 0\leq F_i\lt k $ 。
- $ \texttt{add}\quad i\quad j $ ：将 $ F_i+F_j $ 添加到序列末尾。你要保证 $ 0\leq i,j\lt k $ 。
- $ \texttt{subtract}\quad i\quad j $ ：将 $ F_i-F_j $ 添加到序列末尾。你要保证 $ 0\leq i,j\lt k $ 。
- $ \texttt{multiply}\quad i\quad j $ ：将 $ F_i\times F_j $ 添加到序列末尾。你要保证 $ 0\leq i,j\lt k $ 。
- $ \texttt{xor}\quad i\quad j $ ：将 $ F_i\oplus F_j $ 添加到序列末尾。你要保证 $ 0\leq i,j\lt k $ 。
- $ \texttt{compare}\quad i\quad j $ ：若 $ F_i < F_j $ 将 $ 1 $ 添加到序列末尾，否则将 $ 0 $ 添加到序列末尾。你要保证 $ 0\leq i,j\lt k $ 。

你可以执行至多 $ 10^6 $ 次操作，并保证序列 $ F $ 的每个数都是 $ [0,10^9] $ 范围内的整数。在你的最后一次操作执行完成后，序列 $ F $ 的最后一个数等于原序列 $ [F_0,F_1,\cdots,F_{N-1}] $ 的逆序对数量。

#### 输入格式

一个整数 $ N $ 。

#### 输出格式

第一行一个整数 $ M $ ，表示你的操作次数。你要保证 $ 0\leq M\leq 10^6 $ 。

接下来 $ M $ 行，每行一个操作。你要保证每个操作都合法。

#### 数据范围

$ 1\leq N\leq 7000 $ ，数据有梯度。
























