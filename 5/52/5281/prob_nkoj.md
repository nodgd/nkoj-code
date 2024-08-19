# 【集训队互测2022】广为人知题

#### 题目描述

> This problem might be well-known in some countries, but how do other countries learn about such problems if nobody poses them?

给定一个长度为 $ n $ 的字符串 $ S $ ，字符集为小写英文字母。

给定 $ m $ 个模式串，第 $ i $ 个为 $ S[\mathrm{tl}_i \cdots \mathrm{tr}_i] $ （ $ S $ 的下标从 $ 1 $ 开始）。

现有 $ q $ 次查询，每次给出 $ [\mathrm{ql}_i, \mathrm{qr}_i] $ ，求所有模式串在 $ S[\mathrm{ql}_i \cdots \mathrm{qr}_i] $ 中的出现次数之和。



#### 输入格式

第一行为三个整数 $ n, m, q $ 。

第二行为一个长度为 $ n $ 的字符串 $ S $ 。

接下来的 $ m $ 行，每行两个整数 $ \mathrm{tl}_i, \mathrm{tr}_i $ 。

接下来的 $ q $ 行，每行两个整数 $ \mathrm{ql}_i, \mathrm{qr}_i $ 。


#### 输出格式

 $ q $ 行，每行一个整数，依次表示每个查询的答案。




























<p>小Hi：上次我们已经学习了后缀自动机了，今天我们再来解决一个用到后缀自动机的问题。</p>
   <p>小Ho：好！那我们开始吧！</p>
   <p>小Hi：现在我们要对K=1..length(S)求出所有长度为K的子串中出现次数最多的子串的出现次数。小Ho你有什么想法么？</p>
   <p>小Ho：我有一个Naive的想法。在上上周我们已经知道对于SAM中的一个状态st，endpos(st)就是st这个状态包含的子串在S中的所有结束位置（st包含所有子串都具有相同的结束位置集合）。每个不同的结束位置就对应了一次出现次数。所以如果我们能在构造SAM的过程中把endpos也都求出来，应该就能解决这个问题了。</p>
   <p>小Hi：你这个思路不错，但是复杂度有些高。我们用|endpos(st)|表示endpos(st)的大小。那么对于一个状态st，|endpos(st)|最坏可能到达O(length(S))的级别，所有状态的|endpos(st)|之和最坏也可能达到O(length(S)^2)级别。</p>
   <p>小Hi：比如对于S="aaaaa"，其状态如下，容易发现Σ|endpos(st)| = 1 + 2 + 3 + ...。</p>

 <table class="table table-bordered table-hover" style="width:50%;">
    <thead>
     <tr>
      <th>状态</th>
      <th>子串</th>
      <th>endpos</th>
     </tr>
    </thead>
    <tbody>
     <tr>
      <td>S</td>
      <td>空串</td>
      <td></td>
     </tr>
     <tr>
      <td>1</td>
      <td>a</td>
      <td>{1,2,3,4,5}</td>
     </tr>
     <tr>
      <td>2</td>
      <td>aa</td>
      <td>{2,3,4,5}</td>
     </tr>
     <tr>
      <td>3</td>
      <td>aaa</td>
      <td>{3,4,5}</td>
     </tr>
     <tr>
      <td>4</td>
      <td>aaaa</td>
      <td>{4,5}</td>
     </tr>
     <tr>
      <td>5</td>
      <td>aaaaa</td>
      <td>{5}</td>
     </tr>
    </tbody>
   </table>

 <p>小Ho：所以如果我们对每个状态维护endpos的话，复杂度至少也是O(length(S)^2)的哦？那我们能不能只维护endpos(st)的大小，即|endpos(st)|，而不维护具体的endpos(st)呢？就像我们在上周只维护了maxlen(st)和minlen(st)，而不维护具体的substrings(st)。</p>
   <p>小Hi：你这个想法也很不错。可惜如果用上周的增量法建SAM时维护|endpos(st)|的话，额外的代价有点高。举个例子，假设我们已经建好了S="aaaaa"的SAM：</p>
   <table class="table table-bordered table-hover" style="width:50%;">
    <thead>
     <tr>
      <th>状态</th>
      <th>子串</th>
      <th>endpos</th>
      <th>｜endpos｜</th>
     </tr>
    </thead>
    <tbody>
     <tr>
      <td>S</td>
      <td>空串</td>
      <td></td>
      <td></td>
     </tr>
     <tr>
      <td>1</td>
      <td>a</td>
      <td>{1,2,3,4,5,6}</td>
      <td>5</td>
     </tr>
     <tr>
      <td>2</td>
      <td>aa</td>
      <td>{2,3,4,5,6}</td>
      <td>4</td>
     </tr>
     <tr>
      <td>3</td>
      <td>aaa</td>
      <td>{3,4,5,6}</td>
      <td>3</td>
     </tr>
     <tr>
      <td>4</td>
      <td>aaaa</td>
      <td>{4,5,6}</td>
      <td>2</td>
     </tr>
     <tr>
      <td>5</td>
      <td>aaaaa</td>
      <td>{5,6}</td>
      <td>1</td>
     </tr>
    </tbody>
   </table>

 <p>当我们增加一个字符'a'，建立S="aaaaaa"的SAM：</p>
