#include <bits/stdc++.h>
using namespace std;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
bool isLeap(int y){
	return (y % 4 ==0 && y % 100 != 0) || (y % 400 == 0);
}
int digitSum(int x){
	int  s = 0;
	while (x > 0 ){
		s + = x % 10; x /= 10;
		return s;
	}
}
}