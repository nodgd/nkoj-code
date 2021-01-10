## AND和OR

2秒，256MB

#### 问题描述

老八有一个整数序列 $a_1,a_2,\cdots,a_n$ 。

老八想找一个三元组 $(i,j,k)$ ，满足 $1\leq i\lt j\lt k\leq n$ ，且 $a_i\texttt{ or }(a_j\texttt{ and }a_k)$ 最大，求这个最大值。

#### 输入格式

输入一个整数 $n$ 。

第二行 $n$ 个整数 $a_1,\cdots,a_n$ 。

#### 输出格式

输出一个整数答案。
 
#### 样例1

样例输入
```plant
3
2 4 6
```
样例输出
```plant
6
```
样例解释  
只能选 $(i,j,k)=(1,2,3)$ ，则 $a_i\texttt{ or }(a_j\texttt{ and }a_k)=2\texttt{ or }(4\texttt{ and }6)=6$ 。

#### 样例2

样例输入
```plant
4
2 8 4 7
```
样例输出
```plant
12
```
样例解释  
选择 $(i,j,k)=(2,3,4)$ 。

#### 数据范围

对于20%的数据， $n\leq 300$ ；

对于40%的数据， $n\leq 2000$ ， $0\leq a_i\leq 4000$ ；

对于70%的数据， $n\leq 10^5$ ， $0\leq a_i\leq 2\times 10^5$ ；

对于100%的数据， $3\leq n\leq 10^6$ ， $0\leq a_i\leq 2\times 10^6$ 。


