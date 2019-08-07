#include<cstdio>
#define I int
struct P{I x,y;};I u[]={0,0,1,1},v[]={0,1,0,1},K,X,Y;I solve(I k,I x,I y,P p){I m=1<<k-1,d=(p.x>=x+m)*2+(p.y>=y+m),i;printf("%d %d %d\n",x+m-(d>>1),y+m-(d&1),d+1);for(i=0;k>1&&i<4;i++)solve(k-1,x+u[i]*m,y+v[i]*m,d==i?p:(P){x+m-1+u[i],y+m-1+v[i]});}main(){scanf("%d%d%d",&K,&X,&Y);solve(K,1,1,(P){X,Y});}