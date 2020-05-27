#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <time.h>
using namespace std;

int N , M , Range , QNum;
struct
{
      int x1 , x2 , y1 , y2;
}Ret[100005];
struct
{
      int T , y1 , y2;
      long long Ans;
}So[100005];
struct
{
      int y , pl;
      bool mark;
}Rec[400005];
struct
{
      int x , y1 , y2 , kind , belong;
      bool op;
}Query[400005];
struct
{
      int Nowmin , NowLen , Delta , HisMdel , HisMnum;
      long long Sum;
}F[1600005];

int Min( int a , int b ) { if( a < b ) return a; else return b; }

void Init()
{
     scanf("%d" , &N);
     for(int i=1;i<=N;i++)
     {
          int x1, y1, x2, y2;
          scanf("%d%d%d%d", &x1, &y1, &x2, &y2);
          swap(x1, x1 > x2 ? x2 : x1);
          swap(y1, y1 > y2 ? y2 : y1);
          Ret[i].x1 = x1;
          Ret[i].y1 = y1;
          Ret[i].x2 = x2;
          Ret[i].y2 = y2;
          // scanf("%d%d%d%d" , &Ret[i].x1 , &Ret[i].y1 , &Ret[i].x2 , &Ret[i].y2);

     }
     scanf("%d" , &M);
     for(int i=1;i<=M;i++) 
     {
             scanf("%d" , &So[i].T);
             So[i].Ans = 0;
     }
}     

void Qsort( int s , int t )
{
     if( s >= t ) return;
     int i = s , j = t , r = Rec[rand()%(t-s+1)+s].y;
     while( i <= j )
     {
            while( Rec[i].y < r ) i++;
            while( Rec[j].y > r ) j--;
            if( i <= j )
            {
                Rec[0] = Rec[i]; Rec[i] = Rec[j]; Rec[j] = Rec[0];
                i++;
                j--;
            }
     }
     Qsort( s , j );
     Qsort(j+1, t );
}

void Qsort2( int s , int t )
{
     if( s >= t ) return;
     int i = s , j = t , r = rand()%(t-s+1)+s;
     int Rx = Query[r].x , Rk = Query[r].kind;
     while( i <= j )
     {
            while( (Query[i].x<Rx)||((Query[i].x==Rx)&&(Query[i].kind<Rk)) ) i++;
            while( (Query[j].x>Rx)||((Query[j].x==Rx)&&(Query[j].kind>Rk)) ) j--;
            if( i <= j )
            {
                Query[0] = Query[i]; Query[i] = Query[j]; Query[j] = Query[0];
                i++;
                j--;
            }
     }
     Qsort2( s , j );
     Qsort2(j+1, t );
}
     
void BuildTree( int v , int s , int t )
{
     if( s == t )
     {
         F[v].Nowmin   = 0;
         F[v].NowLen   = Rec[t].y-Rec[t-1].y;
         F[v].Delta    = 0;
         F[v].HisMdel  = 0;
         F[v].HisMnum  = 0;
         F[v].Sum = 0;
         return;
     }
     BuildTree(  v<<1    ,  s , (s+t)/2 );
     BuildTree( (v<<1)+1 , (s+t)/2+1 , t );
 
     F[v].Nowmin = 0;
     F[v].NowLen = F[v<<1].NowLen + F[(v<<1)+1].NowLen;
     F[v].Delta  = 0;
     F[v].HisMdel = F[v].HisMnum = 0;
     F[v].Sum = 0;
}
     

void Prepare()
{
     int Num = 0;
     for(int i=1;i<=N;i++) 
     {
             Rec[++Num].y = Ret[i].y1-1; Rec[Num].pl = i; Rec[Num].mark = true;
             Rec[++Num].y = Ret[i].y2;    Rec[Num].pl = i; Rec[Num].mark = false;
     }
     for(int i=1;i<=M;i++)
     {
             Rec[++Num].y = -So[i].T-1;  Rec[Num].pl = N+i; Rec[Num].mark = true;
             Rec[++Num].y =  So[i].T;     Rec[Num].pl = N+i; Rec[Num].mark = false;
     } 
     Qsort( 1 , Num );
     Range = 0;
     for(int i=1;i<=Num;i++)
     {
             if( (i==1)||(Rec[i].y!=Rec[i-1].y) ) Rec[++Range].y = Rec[i].y;
             if( (Rec[i].pl<=N)&&(Rec[i].mark) )  Ret[Rec[i].pl].y1  = Range+1;
             if( (Rec[i].pl<=N)&&(!Rec[i].mark) ) Ret[Rec[i].pl].y2  = Range;
             if( (Rec[i].pl>N) &&(Rec[i].mark) )  So[Rec[i].pl-N].y1 = Range+1;
             if( (Rec[i].pl>N) &&(!Rec[i].mark) ) So[Rec[i].pl-N].y2 = Range;
     }
     Rec[0].y = Rec[1].y;
     
     QNum = 0;
     for(int i=1;i<=N;i++)
     {
             Query[++QNum].x = Ret[i].x1;   Query[QNum].y1 = Ret[i].y1; Query[QNum].y2 = Ret[i].y2; Query[QNum].kind = 1;
             Query[++QNum].x = Ret[i].x2+1; Query[QNum].y1 = Ret[i].y1; Query[QNum].y2 = Ret[i].y2; Query[QNum].kind = -1;
     }
     for(int i=1;i<=M;i++)
     {
             Query[++QNum].x = -So[i].T-1;  Query[QNum].y1 = So[i].y1;  Query[QNum].y2 = So[i].y2; Query[QNum].kind = 2; Query[QNum].belong = i; Query[QNum].op = false;
             Query[++QNum].x =    So[i].T;  Query[QNum].y1 = So[i].y1;  Query[QNum].y2 = So[i].y2; Query[QNum].kind = 2; Query[QNum].belong = i; Query[QNum].op = true;
     }
     
     Qsort2( 1 , QNum );
     BuildTree( 1 , 1 , Range );
	// printf("ok\n");
	// for(int i=1;i<=Range;i++) printf(" %d " , Rec[i].y ); printf("\n");
	// for(int i=1;i<=QNum;i++) printf(" %d %d %d %d \n" , Query[i].x , Query[i].y1 , Query[i].y2 , Query[i].kind );
}        

void GetDelta( int v , int del , int Num )
{
     F[v].Nowmin += del;
     F[v].Delta  += del;
          if( F[v].Delta <  F[v].HisMdel ) { F[v].HisMdel = F[v].Delta; F[v].HisMnum  = Num; }
     else if( F[v].Delta == F[v].HisMdel )                              F[v].HisMnum += Num;
     F[v].Sum += (long long)F[v].NowLen*Num*(F[v].Nowmin==0);
}
    
void GiveBack( int v )
{
	int p = v<<1;
	if( F[p].Delta+F[v].HisMdel < F[p].HisMdel )
     {
         F[p].HisMdel = F[p].Delta + F[v].HisMdel;
		 F[p].HisMnum  = F[v].HisMnum;
         F[p].Sum += (long long)F[v].HisMnum*F[p].NowLen*(F[p].Nowmin+F[v].HisMdel==0);
     }
     else if( F[p].Delta+F[v].HisMdel == F[p].HisMdel ) 
	 {
		 F[p].Sum += (long long)F[v].HisMnum*F[p].NowLen*(F[p].Nowmin+F[v].HisMdel==0);
		 F[p].HisMnum += F[v].HisMnum;
	 }
	 F[p].Delta    += F[v].Delta;
	 F[p].Nowmin += F[v].Delta;
	 
	 p++;
	if( F[p].Delta+F[v].HisMdel < F[p].HisMdel )
     {
         F[p].HisMdel = F[p].Delta + F[v].HisMdel;
         F[p].Sum += (long long)F[v].HisMnum*F[p].NowLen*(F[p].Nowmin+F[v].HisMdel==0);
		 F[p].HisMnum  = F[v].HisMnum;
     }
     else if( F[p].Delta+F[v].HisMdel == F[p].HisMdel ) 
	 {
		 F[p].Sum += (long long)F[v].HisMnum*F[p].NowLen*(F[p].Nowmin+F[v].HisMdel==0);
		 F[p].HisMnum += F[v].HisMnum;
	 }
	 F[p].Delta    += F[v].Delta;
	 F[p].Nowmin += F[v].Delta;
	 
	 F[v].Delta = F[v].HisMdel = F[v].HisMnum = 0;
}

void GetUp( int v )
{
	F[v].Nowmin = Min( F[v<<1].Nowmin , F[(v<<1)+1].Nowmin );
	F[v].NowLen = 0;
	if( F[v<<1].Nowmin        == F[v].Nowmin ) F[v].NowLen += F[ v<<1     ].NowLen;
	if( F[(v<<1)+1].Nowmin == F[v].Nowmin ) F[v].NowLen += F[(v<<1)+1].NowLen;

	F[v].Sum = F[v<<1].Sum + F[(v<<1)+1].Sum;
}

void Paint( int v , int s , int t , int s1 , int t1 , int del , int Num )
{
     if( s1<=s && t1>=t ) 
     {
         GetDelta( v , del , Num ); 
		 return;
     }
     
     GiveBack( v );
     if( (s+t)/2 >= s1 ) Paint(  v<<1      , s , (s+t)>>1  ,  s1 , t1 , del , Num);
     if( (s+t)/2  < t1 )  Paint( (v<<1)+1 , (s+t)/2+1 , t , s1 , t1 , del , Num );
     GetUp( v );
}

long long GetAns( int v , int s , int t , int s1 , int t1 )
{
	if( s1<=s && t1>=t ) return F[v].Sum;
		
	GiveBack( v );
	long long Res = 0;
	if( (s+t)/2 >= s1 ) Res += GetAns(   v<<1      ,     s , (s+t)/2 , s1 , t1 );
	if( (s+t)/2  <  t1  ) Res += GetAns( (v<<1)+1 , (s+t)/2+1 , t , s1 , t1 );
	return Res;
}

void Work()
{
	 Query[0]           =  Query[1];
     Query[QNum+1] = Query[QNum];
	
     for(int t=1;t<=QNum;t++)
     if( Query[t].kind < 2 )
	 {
		 if( Query[t-1].kind == 2 && Query[t-1].x < Query[t].x  ) Paint( 1 , 1 , Range , 1 , Range , 0 , Query[t].x-Query[t-1].x-1);
		 if( Query[t-1].kind <   2 && Query[t-1].x < Query[t].x  ) Paint( 1 , 1 , Range , 1 , Range , 0 , Query[t].x-Query[t-1].x    );
	      Paint( 1 , 1 , Range , Query[t].y1 , Query[t].y2 , Query[t].kind , 0);
	}
	 else 
	 {
		 if( Query[t-1].kind == 2 && Query[t-1].x<Query[t].x  ) Paint( 1 , 1 , Range , 1 , Range , 0 , Query[t].x-Query[t-1].x );
		 if( Query[t-1].kind <   2 && Query[t-1].x<=Query[t].x) Paint( 1 , 1 , Range , 1 , Range , 0 , Query[t].x-Query[t-1].x+1);
		   if( Query[t].op ) So[Query[t].belong].Ans += GetAns( 1 , 1 , Range , Query[t].y1 , Query[t].y2 );
			                else So[Query[t].belong].Ans  -= GetAns( 1 , 1 , Range , Query[t].y1 , Query[t].y2 );
	}
	
	for(int i=1;i<=M;i++) printf("%I64d\n" , (long long)(So[i].T*2+1)*(So[i].T*2+1)-So[i].Ans);
}

int main()
{
    //freopen("PLAHTE.in","r",stdin);
    //freopen("PLAHTE.out","w",stdout);
      Init();
      Prepare();
      Work();
      fprintf(stderr, "clock=%d\n", clock());
    return 0;
}