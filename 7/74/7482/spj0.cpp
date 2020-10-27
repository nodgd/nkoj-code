#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <iostream>
using namespace std;

const int N=250+5;
const int MaxLen=10000000;

FILE *Input,*Output;

int n,m,sx,sy,tx,ty;
char g[N][N];

inline int check(FILE *Sol){
	int x=sx,y=sy,state=0;
	char ch;
	for (int i=1;i<=MaxLen;++i){
		ch=fgetc(Sol);
		if (ch==EOF || ch=='\n' || ch=='\r') break;
		if (ch=='U') --x;else
		if (ch=='D') ++x;else
		if (ch=='L') --y;else
		if (ch=='R') ++y;else
		{
			printf("Error!\nUnknown operation at Step #%d: %c.\n",i,ch);
            printf("0\n");
			return -1;
		}
		if (x<1 || x>n || y<1 || y>m){
            printf("0\n");
			printf("Error!\nYour solution goes out of the maze at Step #%d: (%d,%d).\n",i,x,y);
			return -1;
		}
		if (islower(g[x][y])) state|=1<<(g[x][y]-'a');else
		if (isupper(g[x][y])){
			if (!(state&(1<<(g[x][y]-'A')))){
                printf("0\n");
				printf("Error!\nYour Step #%d is illegal : you do not have the key to go over (%d,%d).\n",i,x,y);
			return -1;
			}
		}else
		if (g[x][y]=='X'){
            printf("0\n");
			printf("Error!\nYour Step #%d is illegal : (%d,%d) is 'X'.\n",i,x,y);
			return -1;
		}
	}
	if (fgetc(Sol)!=EOF){
        printf("0\n");
		printf("Error!\nYour solution is too long.\n");
		return -1;
	}
	if (x!=tx || y!=ty){
        printf("0\n");
		printf("Error!\nYour solution does not go to the end.\n");
		return -1;
	}
	return __builtin_popcount(state);
}

int main(){
	Input=fopen("input.txt","r");
	Output=fopen("output.txt","r");
	char ch;
	fscanf(Input,"%d%d",&n,&m);
	for (int i=1;i<=n;++i)
		for (int j=1;j<=m;++j){
			do ch=fgetc(Input);while (!isalpha(ch) && ch!='.');
			if (ch=='S') sx=i,sy=j,g[i][j]='.';else
			if (ch=='T') tx=i,ty=j,g[i][j]='.';else
			g[i][j]=ch;
		}
	int t1=0;
    int t2=check(Output);
    // printf("t2=%d\n", t2);return 0;
	if (~t2) {
        if (t2!=t1) {
            printf("0\n");
            printf("Error!\nYour answer is %d while the standard answer is %d.\n",t2,t1);
        }
        else{
            printf("1\n");
        }
    }
	return 0;
}
