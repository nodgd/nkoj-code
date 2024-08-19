# [CF1801G] A task for substrings

4s,1GB

#### 题目描述

给你一个字符串 $ t $ 和 $ n $ 个字符串 $ s_1,s_2,s_3,\dots,s_n $ 。

现在有 $ m $ 个询问，第 $ i $ 个询问给你 $ l_i,r_i $ ，询问 $ t[l_i,r_i] $ 中 $ s_1,s_2,\dots,s_n $ 中的字符串出现了多少次。

形式化地，统计满足 $ t[a,b] $ 在 $ s_1,s_2,\dots,s_n $ 中出现过且 $ l_i \leq a \leq b \leq r_i $ 的 $ (a,b) $ 的个数。

#### 输入格式

第一行两个整数 $ n $ 和 $ m $ 。

第二行一个字符串 $ t $ 。

接下来 $ n $ 行，每行一个字符串 $ s_i $ 。

接下来 $ m $ 行，每行两个整数 $ l,r $ 。

#### 输出格式

输出一行， $ m $ 个整数答案。

#### 数据范围

$ |t| \leq 5 \times 10^6 $   
$ 1\leq n,m \leq 5\times 10^5 $   
$ \sum_{i=1}^n{|s_i|} \leq 10^6 $  
$ 1\leq l_i\leq r_i\leq |t| $  
字符集为小写字母





### 样例输入 #1

```
3 5
abacaba
aba
a
ac
1 7
1 3
2 7
2 5
4 5
```

### 样例输出 #1

```
7 3 5 3 1
```

### 样例输入 #2

```
4 4
abcdca
ab
ca
bcd
openolympiad
1 5
2 2
2 6
1 6
```

### 样例输出 #2

```
2 0 2 3
```











<div style="background:#F0F0F0">
<details>
  <summary>点击查看《阅读材料SAM4》
</summary>
<p>小Hi：我们已经学习了后缀自动机，今天我们再来看这道有意思的题。</p>
<p>小Ho：好！这道题目让我们求的是若干的数字串所有不同子串的和。</p> 
<p>小Hi：你能不能结合后缀自动机的性质来思考如何解决本题？</p>
<p>小Ho：这道题目既然是关于子串，那么我知道从后缀自动机的所有状态中包含的子串的集合恰好对应原串的所有不重复子串。</p>
<p>小Hi：很好。那你可以先简化问题，想想只有一个串怎么做？</p>
<p>小Ho：好的。这个难不倒我。我上次已经知道如何计算一个串所有不同子串的数量，现在这题也类似，只不过计算更加复杂一点。</p>
<p>小Hi：那你可以详细说说。</p>
<p>小Ho：我们举个例子，假设S="1122124"，其实就是我们熟悉的例子"aabbabd"啦。</p>
<img src="http://media.hihocoder.com/problem_images/20161224/14825742571928.png" title="week130-1.png" />   
<table class="table table-bordered table-hover" style="width:70%;">
 <thead>
  <tr>
   <th>状态</th>
   <th>子串</th>
   <th>endpos</th>
   <th>｜valid-substrings｜</th>
   <th>sum</th>
  </tr>
 </thead>
 <tbody>
  <tr>
   <td>S</td>
   <td>空串</td>
   <td></td>
   <td>1</td>
   <td>0</td>
  </tr>
  <tr>
   <td>1</td>
   <td>1</td>
   <td>{1}</td>
   <td>1</td>
   <td>1</td>
  </tr>
  <tr>
   <td>2</td>
   <td>12</td>
   <td>{2}</td>
   <td>1</td>
   <td>12</td>
  </tr>
  <tr>
   <td>3</td>
   <td>12:,2:,:</td>
   <td>{3}</td>
   <td>0</td>
   <td>0</td>
  </tr>
  <tr>
   <td>4</td>
   <td>12:2,2:2,:2</td>
   <td>{4}</td>
   <td>0</td>'
   <td>0</td>
  </tr>
  <tr>
   <td>5</td>
   <td>2</td>
   <td>{2,4}</td>
   <td>1</td>
   <td>2</td>
  </tr>
  <tr>
   <td>6</td>
   <td>12:23,2:23,:23,23,3</td>
   <td>{5}</td>
   <td>2</td>
   <td>26</td>
  </tr>
  <tr>
   <td>7</td>
   <td>12:234,2:234,:234,234,34,4</td>
   <td>{6}</td>
   <td>3</td>
   <td>272</td>
  </tr>
 </tbody>
</table>
<p>小Ho：如果我们能像上面的表格一样求出每个状态中包含的子串的"和"，不妨记为sum(st)。那么我们只要求出Σsum(st)就是答案了。  </p>
<p>小Hi：那你讲讲怎么求出每个状态的和？</p>
<p>小Ho：从初始状态开始一个个递推出来咯。比如我们现在要求状态6也就是{11221,1221,221,21}的和。我们知道到达状态6的边（transition）有2条，分别是trans[4][1]和trans[5][1]。如果我们已经求出sum(4) = 1266, sum(5)=2，那么我们就可以求出sum(6)=(sum(4) * 10 + 1 * |substrings(4)|]) + (sun(5) * 10 + 1 * |substring(5)|) = (12660 + 1 * 3) + (2 * 10 + 1 * 1) = 12684。 </p>
<p>小Ho：换句话说，状态6里的{11221, 1221, 221}这三个子串是从状态4的所有（3个）子串乘以10再加1得到的；状态6里的{21}这个子串是从状态5的所有（1个）子串乘以10再加1得到的。也就是说对于状态st </p>
<p>sum(st) = Σ{sum(x) * 10 + c * |substrings(x)| | trans[x][c] = st}。 </p>
<p>小Ho：我们知道SAM的状态和转移构成了一个有向无环图，我们只要求出状态的拓扑序，依次求出sum(st)即可。</p>
<p>小Hi：不错嘛。那我们回到原题的多个串的情况，怎么解决？</p>
<p>小Ho：多个串我就不会了 ┑(￣Д ￣)┍ </p>
<p>小Hi：还记得我们<a href="https://hihocoder.com/contest/hiho122/problem/1">第122周</a>用后缀数组求多个串的最长公共字串时用到的技巧么？ </p>
<p>小Ho：把多个串用'#'连接起来当作一个串来处理？</p>
<p>小Hi：没错。这次我们也使用这种方法，把所有串用冒号':' (':'的ACII码是58，也就是'0'的ASCII码+10，方便处理) 连接以来。以两个串"12"和"234"为例，"12:234"的SAM如图：</p>
<img src="http://media.hihocoder.com//problem_images/20161224/14825742571036.png" title="week130-2.png" />
<table class="table table-bordered table-hover" style="width:70%;">
 <thead>
  <tr>
   <th>状态</th>
   <th>子串</th>
   <th>endpos</th>
   <th>｜valid-substrings｜</th>
   <th>sum</th>
  </tr>
 </thead>
 <tbody>
  <tr>
   <td>S</td>
   <td>空串</td>
   <td></td>
   <td>1</td>
   <td>0</td>
  </tr>
  <tr>
   <td>1</td>
   <td>1</td>
   <td>{1}</td>
   <td>1</td>
   <td>1</td>
  </tr>
  <tr>
   <td>2</td>
   <td>12</td>
   <td>{2}</td>
   <td>1</td>
   <td>12</td>
  </tr>
  <tr>
   <td>3</td>
   <td>12:,2:,:</td>
   <td>{3}</td>
   <td>0</td>
   <td>0</td>
  </tr>
  <tr>
   <td>4</td>
   <td>12:2,2:2,:2</td>
   <td>{4}</td>
   <td>0</td>'
   <td>0</td>
  </tr>
  <tr>
   <td>5</td>
   <td>2</td>
   <td>{2,4}</td>
   <td>1</td>
   <td>2</td>
  </tr>
  <tr>
   <td>6</td>
   <td>12:23,2:23,:23,23,3</td>
   <td>{5}</td>
   <td>2</td>
   <td>26</td>
  </tr>
  <tr>
   <td>7</td>
   <td>12:234,2:234,:234,234,34,4</td>
   <td>{6}</td>
   <td>3</td>
   <td>272</td>
  </tr>
 </tbody>
</table>
<p>小Ho：看上去如果我们把每个状态中带冒号的子串都排除掉，好像也是可以递推的！</p>
<p>小Hi：没错。如果我们用valid-substrings(st)表示一个状态中所有的不带冒号的子串，那么对于sum(st)我们有类似的递推式</p>
<p>sum(st) = Σ{sum(x) * 10 + c * |valid-substrings(x)| | trans[x][c] = st}</p>
<p>小Ho：那么关键就是|valid-substrings(st)|怎么求出来了？</p>
<p>小Hi：没错。|valid-substrings(st)|代表st中不带冒号的子串个数，这个值恰好就是从初始状态S到状态st的所有"不经过冒号转移的边"的路径数目。</p>
<p>小Ho：好像有点绕。</p>
<p>小Hi：举个例子，对于状态6，如果我们不经过标记为':'的转移，那么从S到状态6一共有2条路径，是S->6和S->5->6，分别对应不带冒号的子串3和23。前面已经提到过SAM的状态和转移构成了一个有向无环图，有向无环图上的路径数目也是一个经典的拓扑排序问题，可以参考<a href="https://hihocoder.com/problemset/problem/1175">之前我们的讨论</a></p>
<p>小Ho：我明白了。建完SAM之后对所有状态拓扑排序，然后按拓扑序递推一边求出|valid-substrings(st)|，一边求出sum(st)就可以了。好了，我写程序去了。</p>

</details>  </div>



