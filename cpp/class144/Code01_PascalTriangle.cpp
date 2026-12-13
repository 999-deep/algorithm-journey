// ============================================================
// 第 144 集【扩展】二项式定理证明和相关题目  ·  Code01_PascalTriangle
// 题目：杨辉三角（洛谷 P5732）
//   给定数字 n，打印杨辉三角的前 n 行。
//   1 <= n <= 20
// 题目链接：https://www.luogu.com.cn/problem/P5732
// 原文件  ：src/class144/Code01_PascalTriangle.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PascalTriangle.cpp -o Code01
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_PascalTriangle {

	static const int MAXN = 20;

	// tri[i][j] 就是组合数 C(i, j)，靠 C(i,j) = C(i-1,j) + C(i-1,j-1) 递推
	inline static long long tri[MAXN][MAXN];

	// 原 java 的 main 里就这一段：先把每行两端置 1，再用组合恒等式填中间
	static void build(int n) {
		for (int i = 0; i < n; i++) {
			tri[i][0] = tri[i][i] = 1;
		}
		for (int i = 1; i < n; i++) {
			for (int j = 1; j < i; j++) {
				tri[i][j] = tri[i - 1][j] + tri[i - 1][j - 1];
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin >> n;
	Code01_PascalTriangle::build(n);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j <= i; j++) {
			// 原 java 是 out.print(tri[i][j] + " ")，行末也带一个空格
			cout << Code01_PascalTriangle::tri[i][j] << " ";
		}
		cout << "\n";
	}
	return 0;
}
#endif