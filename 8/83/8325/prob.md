There are $ N $ jewelry shops numbered $ 1 $ to $ N $ .

Shop $ i $ ( $ 1 \leq i \leq N $ ) sells $ K_i $ kinds of jewels. The $ j $ -th of these jewels ( $ 1 \leq j \leq K_i $ ) has a size and price of $ S_{i,j} $ and $ P_{i,j} $ , respectively, and the shop has $ C_{i,j} $ jewels of this kind in stock.

A jewelry box is said to be **good** if it satisfies all of the following conditions:
- For each of the jewelry shops, the box contains one jewel purchased there.
- All of the following $ M $ restrictions are met. 
 - Restriction $ i $ ( $ 1 \leq i \leq M $ ): $ ( $ The size of the jewel purchased at Shop $ V_i $ $ )\leq ( $ The size of the jewel purchased at Shop $ U_i $ $ )+W_i $ 

Answer $ Q $ questions. In the $ i $ -th question, given an integer $ A_i $ , find the minimum total price of jewels that need to be purchased to make $ A_i $ good jewelry boxes. If it is impossible to make $ A_i $ good jewelry boxes, report that fact.

---

有 $ N $ 家首饰店，编号 $ 1\sim N $ 。

第 $ i(1\leq i\leq N) $ 家首饰店有 $ K_i $ 种首饰出售，其中第 $ j(1\leq j\leq K_i) $ 种首饰体积 $ S_{i,j} $ ，价格 $ P_{i,j} $ ，店里共有 $ C_{i,j} 个。

一个**不错的**首饰盒要满足以下条件：

- 每个首饰店都恰好有一种首饰在盒中；
- 满足如下形式的 $ M $ 个约束条件
 - 第 $ i(1\leq i\leq M) $ 个条件是：(从第 $ V_i $ 家首饰店购买的首饰体积) $ \leq $ (从第 $ U_i $ 家首饰店购买的首饰体积) $ +W_i $ 。

你要回答 $ Q $ 个询问。第 $ i $ 个询问给定整数 $ A_i $ ，请你计算购买首饰组成 $ A_i $ 个不错的首饰盒的最小总费用，或者报告无解。

---

第一行一个整数 $ N $ 。 
接下来 $ N $ 个部分，每个部分描述一家首饰店出售的首饰。 
每一部分第一行一个数 $ K_i $ ，接下来 $ K_i $ 行每行三个数 $ S_{i,j},P_{i,j},C_{i,j} $ 。 
接下来一行，一个整数 $ M $ 。 
接下来 $ M $ 行，每行三个数 $ U_i,V_i,W_i $ 。 
接下来一行，一个整数 $ Q $ 。
接下来 $ Q $ 行，每行一个整数 $ A_i $ 。
以上所有数据均为整数。

---

输出 $ Q $ 行每行一个答案，如果有解输出最小总费用，如果无解输出 $ -1 $ 。

---

$ 1 \leq N \leq 30 $ 
$ 1 \leq K_i \leq 30 $ 
$ 1 \leq S_{i,j} \leq 10^9 $ 
$ 1 \leq P_{i,j} \leq 30 $ 
$ 1 \leq C_{i,j} \leq 10^{12} $ 
$ 0 \leq M \leq 50 $ 
$ 1 \leq U_i,V_i \leq N $ 
$ U_i \neq V_i $ 
$ 0 \leq W_i \leq 10^9 $ 
$ 1 \leq Q \leq 10^5 $ 
$ 1 \leq A_i \leq 3 \times 10^{13} $ 
输入的所有数据均为整数。


---

Let $ (i,j) $ represent the $ j $ -th jewel sold at Shop $ i $ . The answer to each query is as follows:

- $ A_1=1 $ : Making a box with $ (1,2),(2,2),(3,1) $ costs $ 1+1+1=3 $ , which is optimal.
- $ A_2=2 $ : Making a box with $ (1,1),(2,1),(3,1) $ and another with $ (1,2),(2,3),(3,2) $ costs $ (10+10+1)+(1+10+10)=42 $ , which is optimal.
- $ A_3=3 $ : We cannot make three good boxes.






















