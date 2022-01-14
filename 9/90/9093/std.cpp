#include <bits/stdc++.h>
using namespace std;
#define IN inline
#define CO const
typedef long double float128;


const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    scanf("%d\n", &x);
    return x;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}


struct node {float128 x,y;};
IN bool operator<(CO node&a,CO node&b){
	return a.x!=b.x?a.x<b.x:a.y<b.y;
}
IN node operator-(CO node&a,CO node&b){
	return (node){a.x-b.x,a.y-b.y};
}
IN float128 cross(CO node&a,CO node&b){
	return a.x*b.y-a.y*b.x;
}

CO int N=1e5+10;
struct event {int o;float128 x,y;} que[N];
vector<int> to[N];
float128 ans[N];
set<node> conv;

void solve(int x){
	vector<node> stk;
	bool flag=0;
	if(que[x].o==1 and !conv.count((node){que[x].x,que[x].y})){
		node p=(node){que[x].x,que[x].y};
		conv.insert(p),flag=1;
		node l=*--conv.find(p),r=*++conv.find(p);
		if(cross(p-l,r-l)>=0) conv.erase(p),flag=0;
		else{
			while(1){
				set<node>::iterator i=conv.find(p);
				if(++i==conv.end()) break;
				node r1=*i;
				if(++i==conv.end()) break;
				node r2=*i;
				if(cross(r1-p,r2-p)>=0) conv.erase(r1),stk.push_back(r1);
				else break;
			}
			while(1){
				set<node>::iterator i=conv.find(p);
				if(i==conv.begin()) break;
				node l1=*--i;
				if(i==conv.begin()) break;
				node l2=*--i;
				if(cross(l1-p,l2-p)<=0) conv.erase(l1),stk.push_back(l1);
				else break;
			}
		}
	}
	else if(que[x].o==2){
		node p=(node){que[x].x,0};
		conv.insert(p);
		node l=*--conv.find(p),r=*++conv.find(p);
		if(r.x==1e9) r.y=l.y;
		ans[x]=(r.y-l.y)/(r.x-l.x)*(p.x-l.x)+l.y;
		ans[x]*=que[x].y;
		conv.erase(p);
	}
	for(int i=0;i<(int)to[x].size();++i) solve(to[x][i]);
	if(que[x].o==1 and flag){
		conv.erase((node){que[x].x,que[x].y});
		for(int i=0;i<(int)stk.size();++i) conv.insert(stk[i]);
	}
}
int main(){
	//freopen("ABNS.in","r",stdin);
    //freopen("ABNS.out","w",stdout);
	int n=read_int();
	que[0].o=0;
	for(int i=1;i<=n;++i){
		char opt[10];scanf("%s",opt);
		if(opt[0]=='a'){
			que[i].o=1;
			float128 a=read_int(),b=read_int(),c=read_int();
			que[i].x=b/a,que[i].y=c/a;
			to[i-1].push_back(i);
		}
		else if(opt[0]=='b'){
			que[i].o=2;
			float128 A=read_int(),B=read_int();
			que[i].x=B/A,que[i].y=A;
			to[i-1].push_back(i);
		}
		else{
			que[i].o=0;
			to[read_int()].push_back(i);
		}
	}
	conv.insert((node){0,0});
	conv.insert((node){1e9,0});
	solve(0);
	for(int i=1;i<=n;++i)if(que[i].o==2)
		printf("%.9lf\n",(double)ans[i]);
	return 0;
}
