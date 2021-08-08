**Problem Statement**

Given are a positive integer $ N $ and a sequence of length $ 2^N $ consisting of $ 0 $ s and $ 1 $ s: $ A_0,A_1,\ldots,A_{2^N-1} $ . Determine whether there exists a closed curve $ C $ that satisfies the condition below for all $ 2^N $ sets $ S \subseteq \{0,1,\ldots,N-1 \} $ . If the answer is yes, construct one such closed curve.

- Let $ x = \sum_{i \in S} 2^i $ and $ B_S $ be the set of points $ \{ (i+0.5,0.5) | i \in S \} $ .

- If there is a way to continuously move the closed curve $ C $ without touching $ B_S $ so that every point on the closed curve has a negative $ y $ -coordinate, $ A_x = 1 $ .

- If there is no such way, $ A_x = 0 $ .

For instruction on printing a closed curve, see Output below.

**Notes**

 $ C $ is said to be a closed curve if and only if:

-  $ C $ is a continuous function from $ [0,1] $ to $ \mathbb{R}^2 $ such that $ C(0) = C(1) $ .

We say that a closed curve $ C $ can be continuously moved without touching a set of points $ X $ so that it becomes a closed curve $ D $ if and only if:

- There exists a function $ f : [0,1] \times [0,1] \rightarrow \mathbb{R}^2 $ that satisfies all of the following.

  - $ f $ is continuous.

  - $ f(0,t) = C(t) $ .

  - $ f(1,t) = D(t) $ .

  - $ f(x,t) \notin X $ .

---

平面上有 $ N $ 个点，第 $ i(0\leq i\lt N) $ 个点的坐标为 $ (i+0.5,0.5) $ ，你要构造一条曲线，可以缠绕这些点但不能穿过任何一个点，满足以下的条件。

给定一个长度为 $ 2^N $ 的 $ \texttt{01} $ 序列 $ A_0,A_1,\cdots,A_{2^N} $ 。对于 $ \forall S\subseteq \{0,1,\cdots,N\} $ ，如果 $ A_S=1 $ 则在只固定 $ S $ 集合中的点时，曲线可以完全**滑**到 $ y<0 $ 的区域；如果 $ A_S=0 $ 则只固定 $ S $ 集合中的点时，曲线不能完全滑落到 $ y<0 $ 的区域。

>将曲线 $ C $ 定义为：定义域在 $ [0,1] $ 上，值域 $ \subseteq\R^2 $ ，满足 $ C(0)=C(1) $ 的连续函数 $ C(t) $ 。
>
>曲线 $ C $ 可以**滑**到曲线 $ D $ ，定义为：存在一个二元函数 $ f:[0,1]\times[0,1]\to\R^2 $ ，满足以下条件：
>
>-  $ f $ 是连续函数；
>-  $ \forall t\in[0,1],\;f(0,t)=C(t) $ ；
>-  $ \forall t\in[0,1],\;f(1,t)=D(t) $ ；
>
>- $ \forall x\in[0,1],\forall t\in[0,1],\;f(x,t)\notin X $ 。

---

第一行一个整数 $ N (1\leq N\leq 8) $ 。

第二行一个长度为 $ 2^N $ 的 $ \texttt{01} $ 序列 $ A_0,\cdots,A_{2^N} $ 。其中 $ A_0=1 $ ，其余 $ A_S\in\{0,1\} $ 。

---

第一行输出一个字符串，如果有解输出 `Possible` ，如果无解输出 `Impossible` 。

如果有解，第二行输出一个整数 $ L(0\leq L\leq 250000) $ 表示曲线长度，接下来 $ L+1 $ 行每行输出一个点 $ (x_0,y_0),(x_1,y_1),\cdots,(x_L,y_L) $ ，满足以下条件：

- $ x_i,y_i $ 都是整数， $ 0\leq x_i\leq N $ ， $ 0\leq y_i\leq 1 $ ；
- $ |x_i-x_{i+1}|+|y_i-y_{i+1}|=1 $ ；
- $ (x_0,y_0)=(x_L,y_L) $ 。

可以证明如果存在一般曲线符合题意，则也一定存在一条符合上述条件的曲线符合题意。











