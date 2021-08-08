Given are integers $ N $ and $ K $ , and a prime number $ P $ . Find the number, modulo $ P $ , of directed graphs $ G $ with $ N $ vertices that satisfy below. Here, the vertices are distinguishable from each other.

- $ G $ is a tournament, that is, $ G $ contains no duplicated edges or self-loops, and exactly one of the edges $ u \to v $ and $ v \to u $ exists for any two vertices $ u $ and $ v $ . 
- The in-degree of every vertex in $ G $ is at most $ K $ . 
- For any four distinct vertices $ a $ , $ b $ , $ c $ , and $ d $ in $ G $ , it is not the case that all of the six edges $ a \to b $ , $ b \to c $ , $ c \to a $ , $ a \to d $ , $ b \to d $ , and $ c \to d $ exist simultaneously.

---

给定整数 $ N,K $ 和质数 $ P $ ，计算满足如下条件的 $ N $ 个节点的带标号有向图 $ G $ 的数量 $ \bmod P $ 。

- $ G $ 是竞赛图（没有重边和自环，任意两个节点 $ u,v $ 之间要么存在边 $ u \to v $ 要么存在边 $ v \to u $ ）；
- 每个节点的入度不超过 $ K $ ；
- 任意四个不同节点 $ a,b,c,d $ ，这六条边中至少有一条边不在图 $ G $ 中： $ a \to b $ , $ b \to c $ , $ c \to a $ , $ a \to d $ , $ b \to d $ , $ c \to d $ 。

---

$ 4 \leq N \leq 200 $  
$ \frac{N-1}{2} \leq K \leq N-1 $  
$ 10^8 < P < 10^9 $  
$ N,K $ 是整数， $ P $ 是质数

---

Among the  $ 64 $  graphs with four vertices,  $ 8 $  are isomorphic to the forbidden induced subgraphs, and the other  $ 56 $  satisfy the conditions.






