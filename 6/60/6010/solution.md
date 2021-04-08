先拆一下
$$
\begin{align}
&\prod_{i=1}^A\prod_{j=1}^B\prod_{k=1}^C \frac{\rm{lcm}(i,j)}{\gcd(j,k)}^{f(i,j,k)}\\
=&\prod_{i=1}^A\prod_{j=1}^B\prod_{k=1}^C \frac{ij}{\gcd(i,j)\cdot\gcd(j,k)}^{f(i,j,k)}\\
=&\frac{\prod\limits_{i=1}^A\prod\limits_{j=1}^B\prod\limits_{k=1}^C i^{f(i,j,k)} \cdot
\prod\limits_{i=1}^A\prod\limits_{j=1}^B\prod\limits_{k=1}^C j^{f(i,j,k)}}{\prod\limits_{i=1}^A\prod\limits_{j=1}^B\prod\limits_{k=1}^C \gcd(i,j)^{f(i,j,k)} \cdot
\prod\limits_{i=1}^A\prod\limits_{j=1}^B\prod\limits_{k=1}^C \gcd(i,k)^{f(i,j,k)}}
\end{align}
$$
所以关键是算 $ g=\prod\prod\prod i^f $ 和 $ h=\prod\prod\prod \gcd(i,j)^f $ 。

---

### 子问题1： $ f(i,j,k)=1 $ 时

##### 算 $ g $ 很简单

$$
g=\prod\limits_{i=1}^A\prod\limits_{j=1}^B\prod\limits_{k=1}^C i
=\left(\prod\limits_{i=1}^A i\right)^{BC}
=\left(A!\right)^{BC}
$$

预处理阶乘即可。

##### 算 $ h $ 也很简单

$$
\begin{align}
h&=\prod\limits_{i=1}^A\prod\limits_{j=1}^B\prod\limits_{k=1}^C \gcd(i,j)\\
&=\left( \prod\limits_{i=1}^A\prod\limits_{j=1}^B \gcd(i,j) \right)^C\\
&=\left( \prod\limits_{d=1}^{\min(A,B)} d^{\sum\limits_{i=1}^A\sum\limits_{j=1}^B[\gcd(i,j)=d]} \right)^C
\end{align}
$$

把指数提出来
$$
\begin{align}
&\sum\limits_{i=1}^A\sum\limits_{j=1}^B[\gcd(i,j)=d]\\
=&\sum\limits_{i=1}^{A/d} \sum\limits_{j=1}^{B/d}[\gcd(i,j)=1]\\
=&\sum\limits_{i=1}^{A/d} \sum\limits_{j=1}^{B/d}\sum\limits_{t=1}^{\gcd(i,j)}\mu(t)\\
=&\sum\limits_{t=1}^{\min(A,B)/d}\mu(t)\cdot
\sum\limits_{t|i}^{A/d} \sum\limits_{t|j}^{B/d}1\\
=&\sum\limits_{t=1}^{\min(A,B)/d}\mu(t)\left\lfloor \frac A{td}\right\rfloor\left\lfloor \frac B{td} \right\rfloor
\end{align}
$$
再从指数上搬下来
$$
\begin{align}
&\left( \prod\limits_{d=1}^{\min(A,B)} d^{\sum\limits_{i=1}^A\sum\limits_{j=1}^B[\gcd(i,j)=d]} \right)^C\\
=&\left( \prod\limits_{d=1}^{\min(A,B)} d^{\sum\limits_{t=1}^{\min(A,B)/d}\mu(t)\left\lfloor \frac A{td}\right\rfloor\left\lfloor \frac B{td} \right\rfloor} \right)^C\\
=&\left( \prod\limits_{d=1}^{\min(A,B)} \prod_{t=1}^{\min(A,B)/d}
d^{\mu(t)\left\lfloor \frac A{td}\right\rfloor\left\lfloor \frac B{td} \right\rfloor} \right)^C\\
=&\left( \prod\limits_{T=1}^{\min(A,B)} \prod_{t|T}\left(\frac Tt\right) 
^{\mu(t)\left\lfloor \frac A{T}\right\rfloor\left\lfloor \frac B{T} \right\rfloor} \right)^C\\
=&\left( \prod\limits_{T=1}^{\min(A,B)} \left(\prod_{t|T}\left(\frac Tt\right)^{\mu(t)}\right)
^{\left\lfloor \frac A{T}\right\rfloor\left\lfloor \frac B{T} \right\rfloor} \right)^C\\
=&\left( \prod\limits_{T=1}^{\min(A,B)} p(T)
^{\left\lfloor \frac A{T}\right\rfloor\left\lfloor \frac B{T} \right\rfloor} \right)^C\\
\end{align}
$$

---

### 子任务2

































