# Range Reachability Query

10s,512MB

#### 题目描述

给定一张 $ n $ 个点 $ m $ 条边的有向无环图，节点编号 $ 1\sim n $ ，边编号 $ 1\sim m $ 。

进行 $ q $ 次询问，每次给定 $ u_i,v_i,l_i,r_i $ ，判断能否只经过编号在区间 $ [l_i,r_i] $ 内的若干条边从 $ u_i $ 走到 $ v_i $ 。

#### 输入格式

第一行一个整数 $ T $ ，表示数据组数。

接下来 $ m $ 行，每行两个整数 $ x_i,y_i $ ，表示一条从节点 $ x_i $ 到节点 $ y_i $ 的有向边。

接下来 $ q $ 行，每行四个整数 $ u_i,v_i,l_i,r_i $ ，表示一次询问。

#### 输出格式

每组数据输出 $ q $ 行。每次询问输出一行 `YES` 或者 `NO` 。

#### 数据范围

$ 1\leq T\leq 10 $  
$ 2\leq n\leq 50\ 000 $  
$ 1\leq m\leq 100\ 000 $  
$ 1\leq q\leq 50\ 000 $  
$ 1\leq x_i < y_i \leq n $  
$ 1\leq u_i < v_i \leq n $  
$ 1\leq l_i \leq r_i \leq m $  






