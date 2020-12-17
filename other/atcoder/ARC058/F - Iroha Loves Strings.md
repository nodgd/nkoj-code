## ARC058D

5秒，750MB

#### 问题描述

nodgd有 $N$ 个字符串 $s_1,s_2,\cdots,s_N$ ，打算从中选出若干个，按顺序拼接起来。

nodgd希望拼出的字符串总长度为 $K$ ，求字典序最小的方案，保证有解。

#### 输入格式

第一行两个整数 $N,K$ ，接下来 $N$ 行每行一个字符串，只包含小写英文字母。

#### 输出格式

输出一行答案，是一个长度为 $K$ 的字符串。

#### 样例1

样例输入
```plant
3 7
at
coder
codar
```
样例输出
```plant
atcodar
```

#### 样例2

样例输入
```plant
3 7
coder
codar
at
```
样例输出
```plant
codarat
```

#### 样例3

样例输入
```plant
4 13
kyuri
namida
zzzzzzz
aaaaaa
```
样例输出
```plant
namidazzzzzzz
```

#### 数据范围

$1\leq N\leq 200$  
$1\leq K\leq 10^4$  
$1\leq |s_i|\leq K$  
$\sum |s_i|\leq 10^6$


