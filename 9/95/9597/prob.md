# Count Sequences

![](https://www.codechef.com/submit/COUNTSEQ2)

#### 题目描述

给定两个整数 $ N,M $ 。

对于 $ 0\leq x\leq M $ 的每个整数 $ x $ ，分别计算有多少非负整数序列符合以下条件：

- $ \sum_{i=1}^M A_i=N $
- $ \prod_{i=1}^M i^{A_i}=x\pmod M

答案 $ \bmod (10^9+7) $ 。

#### 输入格式

共 $ T $ 组测试数据，第一行一个整数 $ T $ 。

接下来 $ T $ 行，每行两个整数 $ N,M $ 。

#### 输出格式

输出 $ T $ 行，每行 $ M $ 个整数答案。

#### 样例1解释

共有 $ 10 $ 个长度为 $ 3 $ 总和为 $ 3 $ 的非负序列，如下：

- $ [3,0,0]\quad x=1 $ 
- $ [2,1,0]\quad x=2 $ 
- $ [2,0,0]\quad x=0 $ 
- $ [1,0,2]\quad x=0 $ 
- $ [1,2,0]\quad x=1 $ 
- $ [1,1,1]\quad x=0 $ 
- $ [0,3,0]\quad x=2 $ 
- $ [0,2,1]\quad x=0 $ 
- $ [0,1,2]\quad x=0 $ 
- $ [0,0,3]\quad x=0 $ 

#### 数据范围

$ 1\leq T\leq 40 $  
$ 1\leq N\leq 10^9 $  
$ 2\leq M\leq 40 $  





