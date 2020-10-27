#define AnsK 38
#include<stdio.h>
#include<algorithm>
#define R register int
#define I inline
FILE*In,*Parout;
I void Wrong(){
    printf("0\n");
    exit(0);
}
I void PartAccept(){
    printf("0.2\n");
    exit(0);
}
char res[990000];
int len;
I void ReadPar(){
    while(fscanf(Parout,"%c",res+len)!=EOF){
        len++;
        if(len>980000){
            Wrong();
        }
    }
    if(len==0){
        Wrong();
    }
}
I int ReadInt(int l,int r){
    if(r-l>6){
        Wrong();
    }
    int s=0;
    for(R i=l;i!=r;i++){
        if(res[i]<'0'||res[i]>'9'){
            Wrong();
        }
        s=s*10+res[i]-'0';
    }
    return s;
}
I int Find(int l){
    while(l!=len&&res[l]!='\n'){
        l++;
    }
    return l;
}
int st[79800],ed[79800],col[79800],f[401];
I int GetF(int x){
    if(f[x]==x){
        return x;
    }
    f[x]=GetF(f[x]);
    return f[x];
}
I void Merge(int x,int y){
    if(GetF(x)!=GetF(y)){
        f[f[x]]=y;
    }
}
int main(){
    In=fopen("input.txt","r");
    Parout=fopen("output.txt","r");
    int n,m,k,x,y,lt,nlt,s,t;
    fscanf(In,"%d%d%d%d",&n,&m,&s,&t);
    ReadPar();
    lt=Find(0);
    k=ReadInt(0,lt);
    if(k!=AnsK){
        fprintf(stderr, "ansK\n");
        Wrong();
    }
    nlt=lt+1;
    for(R i=0;i!=m;i++){
        fscanf(In,"%d%d",st+i,ed+i);
    }
    for(R i=0;i!=m;i++){
        lt=Find(nlt);
        col[i]=ReadInt(nlt,lt);
        if(col[i]>k){
            fprintf(stderr, "col[i] > k\n");
            Wrong();
        }
        nlt=lt+1;
    }
    if(nlt!=len+1&&nlt!=len){
        fprintf(stderr, "nlt\n");
        Wrong();
    }
    for(R i=1;i<=k;i++){
        for(R j=1;j<=n;j++){
            f[j]=j;
        }
        for(R j=0;j!=m;j++){
            if(col[j]!=i){
                Merge(st[i],ed[i]);
            }
        }
        if(GetF(s)==GetF(t)){
            PartAccept();
        }
    }
    printf("1\n");
    return 0;
}