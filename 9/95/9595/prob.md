# Tree Interval Queries

![](https://www.codechef.com/submit/TREEQUER)

#### 题目描述

一棵 $ N $ 个节点的树，节点编号 $ 1\sim N $ 。调用 `dfs(1,0)` 进行如下DFS，得到 $ st_u $ 表示节点 $ u $ 在DFS时被访问到的时间。
```C++
// let st denote the start times
// let adj[x] be the adjacency list (the list of neighbors) of x
int timer = 1;
void dfs(int s, int p){
	st[s] = timer;
	timer++;
	// iterate over the neighbors in increasing order
	sort(adj[s].begin(), adj[s].end());
	for(int v: adj[s]) {
		if(v != p){
			dfs(v, s);
		}
	}
}
```

接下来进行 $ Q $ 次询问。每次询问给定 $ k $ 个不相交的区间 $ [L_1,R_1],[L_2,R_2],\cdots,[L_k,R_k] $ ，其中 $ 1\leq L_i\leq R_i\leq N $ 且 $ R_i<L_{i+1} $ 。设点集 $ S $ 是 $ st_u $ 在某一个区间 $ [L_i,R_i] $ 的节点 $ u $ 组成的集合，请你计算 $ S $ 集合构成的连通块数量。

部分数据强制在线。

#### 输入格式

第一行输入三个整数 $ N,Q,b $ ，表示树的节点数、询问次数、是否强制在线 $ b\in\{0,1\} $ 。

接下来 $ N-1 $ 行，每行两个整数 $ x,y $ 表示树上一条边。

接下来 $ 2Q $ 行，每 $ 2 $ 行表示一个询问。其中第一行一个整数 $ k $ 表示区间的数量，第二行 $ 2k $ 个整数 $ L_1',R_1',L_2',R_2',\cdots,L_k',R_k' $ 。设 $ ans $ 是上次询问的答案，初值为 $ 0 $ ，实际询问的区间是 $ L_i=L_i'\oplus(ans\cdot b),R_i=R_i'\oplus(ans\cdot b) $ 。

#### 输出格式

每次询问输出一行，一个整数答案。

#### 样例1解释

树的形态如下，中括号里是每个节点的 $ st_u $ 。

<img src="">

第一次询问的区间是 $ [1,3] $ 和 $ [5,6] $ ，节点集合 $ S=\{1,2,3,4,6\} $ ，它们构成一个连通块。

第二次询问的区间是 $ [4,5] $ ，节点集合是 $ \{3,5\} $ ，它们构成两个连通块。

#### 样例2解释

该样例与样例1的区别只在于强制在线。

#### 数据范围

子任务 $ 1(10\%) $ ： $ 1 \leq N \leq 2000 $ ， $ \sum k \leq 2000 $ ， $ b = 0 $ ；  
子任务 $ 2(25\%) $ ： $ 1 \leq N \leq 10^5 $ ， $ \sum k \leq 10^5 $ ， $ b = 0 $ ；  
子任务 $ 3(30\%) $ ： $ b=0 $ ；  
子任务 $ 4(35\%) $ ： $ b=1 $ 。

所有测试数据：  
$ 1 \leq N,Q \leq 5\times 10^5 $  
$ b \in \{0,1\} $  
$ 1\leq k\leq 5\times 10^5 $  
$ \sum k \leq 5 \times 10^5 $  
$ 1 \leq L_i \leq R_i \leq N $  
$ R_i < L_{i+1} $  










