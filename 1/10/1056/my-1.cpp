#include <cstdio>
#include <cstdlib>
using namespace std;
int N;
void _solve(int a1,int b1,int a2,int b2)
{
    int a3=a1+a2,b3=b1+b2;
    if(a3<=N&&b3<=N)
    {
        _solve(a1,b1,a3,b3);
        printf("%d/%d\n",a3,b3);
        _solve(a3,b3,a2,b2);
    }
}
int main()
{
    scanf("%d",&N);
    printf("0/1\n");
    _solve(0,1,1,1);
    printf("1/1\n");
    return 0;
}