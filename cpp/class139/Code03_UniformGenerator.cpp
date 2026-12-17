// ============================================================
// 第 139 集【扩展】裴蜀定理和扩展欧几里得算法  ·  Code03_UniformGenerator
// 题目：均匀生成器（POJ 1597 Uniform Generator）
//   seed(1)=0，seed(i+1)=(seed(i)+step)%mod，问能否生成 0~mod-1 全部数字，
//   能则 "Good Choice"，否则 "Bad Choice"，按固定宽度格式输出。
// 题目链接：http://poj.org/problem?id=1597
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_UniformGenerator.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_UniformGenerator {

	// 能走遍 0~mod-1 当且仅当 gcd(step,mod)==1，
	// 因为 seed 序列的周期是 mod / gcd(step,mod)
	static int gcd(int a, int b) {
		return b == 0 ? a : gcd(b, a % b);
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int step, mod;
	while (cin >> step >> mod) {
		cout << setw(10) << step << setw(10) << mod << "    ";
		cout << (Code03_UniformGenerator::gcd(step, mod) == 1 ? "Good Choice" : "Bad Choice") << "\n";
		cout << " \n";
	}
	return 0;
}
#endif