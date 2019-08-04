#include <stdio.h>
#include <string.h>
#include <math.h>
#include <bitset>
#include <map>
#include <set>
#include <algorithm>
using namespace std ;

typedef long long LL ;

// const int MAXN = 100005 ;
// const int mod = 1e9 + 7 ;
const int MAXN = 5005;
const int mod = 19930125;

int p[MAXN] ;
int t1[MAXN] , t2[MAXN] ;
int n , k ;

void add ( int& x , int y ) {
    x += y ;
    while ( x >= mod ) x -= mod ;
    while ( x < 0 ) x += mod ;
}

void preprocess () {
    p[0] = 1 ;
    for ( int i = 1 ; ; ++ i ) {
        t1[i] = i * ( 3 * i - 1 ) / 2 ;
        t2[i] = i * ( 3 * i + 1 ) / 2 ;
        if ( t1[i] >= MAXN ) break ;
    }
    for ( int i = 1 ; i < MAXN ; ++ i ) {
        p[i] = 0 ;
        for ( int j = 1 , flag = 1 ; ; ++ j , flag *= -1 ) {
            if ( t1[j] <= i ) add ( p[i] , flag * p[i - t1[j]] ) ;
            else break ;
            if ( t2[j] <= i ) add ( p[i] , flag * p[i - t2[j]] ) ;
            else break ;
        }
    }
}

void solve () {
    scanf ( "%d%d" , &n , &k ) ;
    int ans = p[n] ;
    for ( int j = 1 , flag = -1 ; ; ++ j , flag *= -1 ) {
        if ( k * t1[j] <= n ) add ( ans , flag * p[n - k * t1[j]] ) ;
        else break ;
        if ( k * t2[j] <= n ) add ( ans , flag * p[n - k * t2[j]] ) ;
        else break ;
    }
    printf ( "%d\n" , ans ) ;
}

int main () {
    preprocess () ;
    scanf("%d", &n);
    printf("%d\n", (p[n] - 1 + mod) % mod);

    /*
    int T ;
    scanf ( "%d" , &T ) ;
    for ( int i = 1 ; i <= T ; ++ i ) {
        solve () ;
    }
    */

    return 0 ;
}
// --------------------- 
// 作者：poursoul 
// 来源：CSDN 
// 原文：https://blog.csdn.net/u013368721/article/details/45827909 
// 版权声明：本文为博主原创文章，转载请附上博文链接！