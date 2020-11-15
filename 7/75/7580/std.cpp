#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
  string S;
  cin >> S;
  int N = S.size(),ans = 0,memo = 0;
  for(int i=0; i<N-1; i++){
    if(S[i] == 'A'){
      memo++;
    }
    else if(S[i] == 'B' && S[i+1] == 'C'){
      ans += memo;
      i ++;
    }
    else{
      memo = 0;
    }
  }
  cout << ans << endl;
}