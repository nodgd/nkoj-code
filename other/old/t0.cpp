#include<bits/stdc++.h> 
using namespace std; 
int main() 
{ 
    typedef unsigned int u32; 
    const u32 mod = 1000000007; 
    freopen("ceshi.out","w",stdout); 
    for (register u32 i=1, res=1;i<=1000000000;i++) 
    { 
        res = 1ll*i*res%mod; 
        if (i==1u||i%1000000u==0u) printf("%u\n",res); 
    } 
}