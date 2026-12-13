// ============================================================
// 第 129 集【扩展】动态规划优化专题3-倍增优化  ·  Code03_CountRepetitions
// 题目：统计重复个数
//   如果字符串 x 删除一些字符可以得到 y，则说 y 可以从 x 中获得。
//   s1 拼接 a 次记为 x，s2 拼接 b 次记为 y；y 再拼接 m 次后仍能从 x 中获得，求最大的 m。
// 题目链接：https://leetcode.cn/problems/count-the-repetitions/
// 原文件  ：src/class129/Code03_CountRepetitions.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CountRepetitions.cpp -o Code03
// 提交 LeetCode 时把结构体名改成 Solution（方法名 getMaxRepetitions 不变）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_CountRepetitions {

	// 该题的题解中有很多打败比例优异，但是时间复杂度不是最优的方法
	// 如果数据苛刻一些，就通过不了，所以一定要做到时间复杂度与a、b的值无关
	// 本方法时间复杂度O(s1长度 * s2长度)，一定是最优解，而且比其他方法更好理解
	static int getMaxRepetitions(string str1, int a, string str2, int b) {
		vector<char> s1(str1.begin(), str1.end());
		vector<char> s2(str2.begin(), str2.end());
		int n = (int)s1.size();
		// next[i][j] : 从i位置出发，至少需要多少长度，能找到j字符
		vector<vector<int>> next(n, vector<int>(26, 0));
		// 时间复杂度O(s1长度 + s2长度)
		if (!find(s1, n, next, s2)) {
			return 0;
		}
		// st[i][p] : 从i位置出发，至少需要多少长度，可以获得2^p个s2
		vector<vector<long long>> st(n, vector<long long>(30, 0));
		// 时间复杂度O(s1长度 * s2长度)
		for (int i = 0, cur, len; i < n; i++) {
			cur = i;
			len = 0;
			for (char c : s2) {
				len += next[cur][c - 'a'];
				cur = (cur + next[cur][c - 'a']) % n;
			}
			st[i][0] = len;
		}
		// 时间复杂度O(s1长度)
		for (int p = 1; p <= 29; p++) {
			for (int i = 0; i < n; i++) {
				st[i][p] = st[i][p - 1] + st[(int)((st[i][p - 1] + i) % n)][p - 1];
			}
		}
		long long ans = 0;
		// 时间复杂度O(1)
		for (int p = 29, start = 0; p >= 0; p--) {
			if (st[start % n][p] + start <= 1LL * n * a) {
				ans += 1LL << p;
				start += (int)st[start % n][p];
			}
		}
		return (int)(ans / b);
	}

	// 时间复杂度O(s1长度 + s2长度)
	static bool find(const vector<char>& s1, int n, vector<vector<int>>& next, const vector<char>& s2) {
		vector<int> right(26, -1);
		for (int i = n - 1; i >= 0; i--) {
			right[s1[i] - 'a'] = i + n;
		}
		for (int i = n - 1; i >= 0; i--) {
			right[s1[i] - 'a'] = i;
			for (int j = 0; j < 26; j++) {
				if (right[j] != -1) {
					next[i][j] = right[j] - i + 1;
				} else {
					next[i][j] = -1;
				}
			}
		}
		for (char c : s2) {
			if (next[0][c - 'a'] == -1) {
				return false;
			}
		}
		return true;
	}
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main；这里给一个手工读入的测试入口
int main() {
	string s1, s2;
	int a, b;
	if (!(cin >> s1 >> a >> s2 >> b)) return 0;
	cout << Code03_CountRepetitions::getMaxRepetitions(s1, a, s2, b) << "\n";
	return 0;
}
#endif