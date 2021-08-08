Given are an integer  $ K $  and integers  $ a_1,\dots, a_K $ . Determine whether a sequence  $ P $  satisfying below exists. If it exists, find the lexicographically smallest such sequence.

- Every term in  $ P $  is an integer between  $ 1 $  and  $ K $  (inclusive).
- For each  $ i=1,\dots, K $ ,  $ P $  contains  $ a_i $  occurrences of  $ i $ .
- For each term in  $ P $ , there is a contiguous subsequence of length  $ K $  that contains that term and is a permutation of  $ 1,\dots, K $ .

---

给定整数 $ K $ 和 $ K $ 个整数 $ a_1,\cdots,a_K $ ，判断是否存在一个序列 $ P $ 满足以下条件；如果存在，请找出字典序最小的一个符合要求的序列。

- 序列 $ P $ 的每个数都是范围 $ [1,K] $ 内的整数；
- 对于 $ i=1,2,\cdots,K $ ，数字 $ i $ 在序列 $ P $ 中出现恰好 $ a_i $ 次；
- 对于序列 $ P $ 的每个数，都存在一个长度为 $ K $ 且包含这个数的连续子序列，这个连续子序列恰好是 $ 1\sim K $ 的一个排列。

---

第一行一个整数 $ K $ 。  
第二行 $ K $ 个整数 $ a_1,\cdots,a_k。

---

如果无解输出 $ -1 $ ，否则输出一行若干个数，表示字典序最小的符合条件的序列 $ P $ 。

---

For example, the fifth term, which is  $ 2 $ , is in the subsequence  $ (2, 3, 1) $  composed of the fifth, sixth, and seventh terms.

---

$ 1 \leq K \leq 100 $  
$ 1 \leq a_i \leq 1000 \quad (1\leq i\leq K) $  
$ a_1 + \dots + a_K\leq 1000 $  
All values in input are integers.

---

