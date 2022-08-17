# BFS before DFS

https://www.codechef.com/submit/BFSDFS

#### 题目描述

Alice和Bob在同一棵树上遍历。这棵树上有 $ N $ 个节点，每个节点度数不超过 $ 6 $ 。

Alice采用DFS遍历，Bob采用BFS遍历。遍历时如果下一个节点有很多种选择，两人都会随机选择其中一个。你可以参考如下伪代码来理解：

```plain
// Alice's DFS traversal
dfs(u):
    // Let C denote the set of children of u
    shuffle(C)
    // Let the current state of C be [C[1], C[2], ..., C[k]]
    for i from 1 to k:
        dfs(C[i])

// Bob's BFS traversal
queue Q
Q.push(1)
while Q is not empty:
    u = front(Q)
    pop(Q)
    // Let C denote the set of children of u
    shuffle(C)
    // Let the current state of C be [C[1], C[2], ..., C[k]]
    for i from 1 to k:
        Q.push(C[i])
```

Alice和Bob每到一个节点，都会记录下到达该节点的时间：设 $ A_u $ 表示Alice到达节点 $ u $ 之前到达过的节点数量， $ B_u $ 表示Bob到达节点 $ u $ 之前到达过的节点数量。

求 $ A_u<B_u $ 的节点 $ u $ 的数量的期望 $ \bmod 998\ 244\ 353 $ 。

#### 输入格式

第一行一个整数 $ T $ ，表示数据组数。

每组数据第一行一个整数 $ N $ ，接下来 $ N - 1 $ 行，每行两个整数 $ u_i,v_i $ 表示树上一条边。

保证每个节点的度数不超过 $ 6 $ 。

#### 输出格式

每组测试数据输出一行一个整数答案。

#### 样例1解释

第1组，DFS遍历的顺序可能是 $ [1,2,3,4] $ 或者 $ [1,4,2,3] $ ，BFS遍历的顺序可能是 $ [1,2,4,3] $ 或者 $ [1,4,2,3] $ 。分别讨论这 $ 2\times 2=4 $ 种情况，可以得到答案是 $ \frac 34 $ ，在取模意义下等于 $ 249561089 $ 。

#### 数据范围

$ 1\leq T\leq 50 $  
$ 1\leq N\leq 200 $  
$ \sum N \leq 300 $  
$ 1\leq u_i,v_i \leq N $  
每个节点度数不超过 $ 6 $ 













