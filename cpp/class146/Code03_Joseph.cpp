// ============================================================
// 第 146 集【扩展】康托展开、约瑟夫环、完美洗牌  ·  Code03_Joseph
// 题目：约瑟夫环问题（洛谷 P8671）
//   1~n 这些点首尾相接成环，从 1 号点从数字 1 开始报数，报到 k 的节点删除，
//   下一个节点重新从 1 报数，最后剩下的节点编号就是答案。
//   1 <= n, k <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P8671
// 原文件  ：src/class146/Code03_Joseph.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Joseph.cpp -o Code03
// 提交    ：提交洛谷时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Joseph {

	// 经典递推：只剩一个人的编号是 1，每往回加一个人，编号整体往右挪 k 位
	static int compute(int n, int k) {
		int ans = 1;
		for (int c = 2; c <= n; c++) {
			ans = (ans + k - 1) % c + 1;
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 Java main：读 n 和 k，输出答案
	int n, k;
	if (scanf("%d %d", &n, &k) != 2) {
		return 0;
	}
	printf("%d\n", Code03_Joseph::compute(n, k));
	return 0;
}
#endif