// ============================================================
// 第 146 集【扩展】康托展开、约瑟夫环、完美洗牌  ·  Code04_JosephFollowUp
// 题目：约瑟夫环问题加强（来自真实大厂笔试，对数器验证）
//   1~n 首尾相接成环，游戏一共 n-1 轮，第 i 轮报到 arr[i] 的节点被删除，
//   下一个节点重新从 1 报数。返回最后剩下的节点编号。
//   1 <= n, arr[i] <= 10^6
// 题目链接：（无公开链接，原 java 自带对数器验证）
// 原文件  ：src/class146/Code04_JosephFollowUp.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_JosephFollowUp.cpp -o Code04
// 说明    ：joseph1 是链表暴力模拟（对数器用），joseph2 是 O(n) 正式方法；
//           原 java 的 main 就是随机对拍，这里原样保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_JosephFollowUp {

	inline static mt19937 rng{ random_device{}() };

	// 暴力模拟
	// 为了测试
	static int joseph1(int n, vector<int>& arr) {
		if (n == 1) {
			return 1;
		}
		vector<int> next(n + 1);
		for (int i = 1; i < n; i++) {
			next[i] = i + 1;
		}
		next[n] = 1;
		int pre = n, cur = 1;
		for (int i = 1; i < n; i++) {
			for (int cnt = 1; cnt < arr[i]; cnt++) {
				pre = cur;
				cur = next[cur];
			}
			next[pre] = next[cur];
			cur = next[cur];
		}
		return cur;
	}

	// 正式方法
	// 时间复杂度O(n)
	static int joseph2(int n, vector<int>& arr) {
		if (n == 1) {
			return 1;
		}
		int ans = 1;
		// 倒着推：第 i 轮用的报数是 arr[i]，最后一轮是 arr[n-1]，所以 i 从 n-1 递减
		for (int c = 2, i = n - 1; c <= n; c++, i--) {
			ans = (ans + arr[i] - 1) % c + 1;
		}
		return ans;
	}

	// 随机生成每轮报数
	// 为了测试
	static vector<int> randomArray(int n, int v) {
		vector<int> arr(n);
		for (int i = 1; i < n; i++) {
			arr[i] = (int) (rng() % (unsigned) v) + 1;
		}
		return arr;
	}
};

#ifndef NO_MAIN
// 对数器
// 为了测试
int main() {
	int N = 100;
	int V = 500;
	int test = 10000;
	cout << "测试开始" << endl;
	for (int i = 1; i <= test; i++) {
		int n = (int) (Code04_JosephFollowUp::rng() % (unsigned) N) + 1;
		vector<int> arr = Code04_JosephFollowUp::randomArray(n, V);
		int ans1 = Code04_JosephFollowUp::joseph1(n, arr);
		int ans2 = Code04_JosephFollowUp::joseph2(n, arr);
		if (ans1 != ans2) {
			cout << "出错了!" << endl;
		}
	}
	cout << "测试结束" << endl;
	return 0;
}
#endif