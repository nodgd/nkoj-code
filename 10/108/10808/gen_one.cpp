#include<bits/stdc++.h> 
#define ll long long
using namespace std;

mt19937 Rand(0x108dd);
string Ty;
FILE *fin, *fout;
int a_[200005], b_[200005];


int m,a[200100],b[200100],n;
char c[201000];
const int I=1e9;
int rt[201000];
int ls[201000],rs[201000];
int merge(int x,int y){
	if(!x||!y)return x+y;
	if(c[x]=='S'&&b[x]>b[y])swap(x,y);
	if(c[x]=='B'&&b[x]<b[y])swap(x,y);
	ls[x]=merge(ls[x],y);
	if(rand()&1)swap(ls[x],rs[x]);
	return x;
}
int pp(int &x){
	int y=ls[x],z=rs[x],aa=b[x];
	ls[x]=rs[x]=0;
	x=merge(y,z);
	return aa;
}
vector<int>q;
void gs(int &x,int &z){
	if(c[x]=='S'&&b[x]<z||c[x]=='B'&&b[x]>z){
		int o=x;pp(o);
		swap(z,b[x]);
		x=merge(o,x);
	}
} 
int ins(int x){
	for(int i=0;i<q.size();i++)gs(rt[q[i]],x);
	return x;
}
int vis[201000];
int Main(){
	// scanf("%d",&m);
	// for(int i=1;i<=m;i++)scanf("%d",&a[i]);
	// scanf("%d",&n);
	// for(int i=1;i<=n;i++)scanf("%d",&b[i]);
	// scanf("%s",c+1);
	
	// for (int i = 1; i <= m; i ++) {
	// 	fprintf(fin, "%d%c", a[i], i < m ? ' ' : '\n');
	// }


	srand(time(0));
	for(int i=1;i<=n;i++){
		rt[i]=i;
		if(i>1&&c[i-1]==c[i])rt[i]=merge(rt[i],rt[i-1]);
		else if(i>1)q.push_back(i-1);
	}
	q.push_back(n);
	ll ans=0;
	for(int ky=1;ky<=m;ky++){
		// ans+=ins((ans+a[ky])%I);
		// printf("%lld ",ans);
		int fake_a = ((a[ky] - ans) % I + I) % I;
		ans += ins(a[ky]);
		fprintf(fin, "%d%c", fake_a, ky < m ? ' ' : '\n');
		fprintf(fout, "%lld\n", ans);

		for(int i=1;i<q.size();i++)
			if(c[q[i]]==c[q[i-1]])
				vis[q[i-1]]=ky,rt[q[i]]=merge(rt[q[i]],rt[q[i-1]]);
			else if((c[q[i]]!='S')^(b[rt[q[i]]]>b[rt[q[i-1]]]))swap(q[i-1],q[i]);
		vector<int>q2;
		for(int i=0;i<q.size();i++)if(vis[q[i]]!=ky)q2.push_back(q[i]);
		swap(q,q2);
	}
	return 0;
}

int main(int argc, char* argv[]) {
	assert(argc == 5);
	fin = fopen((string(argv[1]) + ".in").c_str(), "w");
	fout = fopen((string(argv[1]) + ".out").c_str(), "w");
	m = atoi(argv[2]);
	n = atoi(argv[3]);
	Ty = argv[4];

	int A = 1e9;
	set<int> sa;
	for (int i = 1; i <= m; i ++) {
		a[i] = Rand() % A;
		if (Ty == "inc") {
			while (sa.count(a[i])) {
				a[i] = Rand() % A;
			}
		} else {
			if (i > max(1, m - 10)) {
				a[i] = a[Rand() % (i - 1) + 1];
			}
		}
		sa.insert(a[i]);
	}
	if (Ty == "inc") {
		sort(a + 1, a + 1 + m);
	} else {
		shuffle(a + 1, a + 1 + m, Rand);
	}
	for (int i = 1; i <= n; i ++) {
		b[i] = b_[i] = Rand() % A;
		c[i] = Rand() & 1 ? 'S' : 'B';
		if (Ty == "S=S") c[i] = 'S';
	}
	


	fprintf(fin, "%d\n", m);
	Main();
	fprintf(fin, "%d\n", n);
	for (int i = 1; i <= n; i ++) {
		fprintf(fin, "%d%c", b_[i], i < n ? ' ' : '\n');
	}
	fprintf(fin, "%s\n", c + 1);
	return 0;
}