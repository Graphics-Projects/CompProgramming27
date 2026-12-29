#include <bits/stdc++.h>
using namespace std;
ifstream fin("files/input.in");
ofstream fout("files/output.out");
int main(){
  long long a, b;
  fin>>a>>b;
  long long S_a = 0, S_b = 0, cp_a = a, cp_b = b;
  for(int d = 1; d * d < a; d++){
    if(a%d == 0){
      S_a += d;
      if(d < a/d){
        S_a += a/d;
      }
    }
  }
  for(int d = 1; d * d < b; d++){
    if(b%d == 0){
      S_b += d;
      if(d < b/d){
        S_b += b/d;
      }
    }
  }
  if(S_a == cp_b && S_b == cp_a) fout << "PRIETENE" << endl;
  else fout << "NU SUNT PRIETENE" << endl;
  return 0;
}
