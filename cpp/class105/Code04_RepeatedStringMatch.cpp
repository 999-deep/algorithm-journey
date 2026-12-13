// ============================================================
// 第 105 集【扩展】字符串哈希原理、代码、题目详解  ·  Code04_RepeatedStringMatch
// 题目：重复叠加字符串匹配（LeetCode 686）
//   给定 a、b，求重复叠加 a 的最小次数，使 b 成为叠加串的子串；不存在返回 -1。
// 题目链接：https://leetcode.cn/problems/repeated-string-match/
// 原文件  ：src/class105/Code04_RepeatedStringMatch.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_RepeatedStringMatch.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution（原版是 public class，方法 repeatedStringMatch）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 重复叠加字符串匹配
// 给定两个字符串a和b，寻找重复叠加字符串a的最小次数，使得字符串b成为叠加后的字符串a的子串
// 如果不存在则返回-1
// 字符串"abc"重复叠加0次是""
// 重复叠加1次是"abc"
// 重复叠加2次是"abcabc"
// 测试链接 : https://leetcode.cn/problems/repeated-string-match/
//
// 同 Code03：原 Java 里数组 hash 与方法 hash 同名，C++ 不允许，这里数组改名 hashv，
// 方法 hash(l, r) 保持原名。

struct Code04_RepeatedStringMatch {

	public:
	static int repeatedStringMatch(const string& str1, const string& str2) {
		const char* s1 = str1.c_str();
		const char* s2 = str2.c_str();
		int n = (int) str1.size();
		int m = (int) str2.size();
		// m / n 向上取整
		int k = (m + n - 1) / n;
		int len = 0;
		for (int cnt = 0; cnt <= k; cnt++) {
			for (int i = 0; i < n; i++) {
				s[len++] = s1[i];
			}
		}
		build(len);
		unsigned long long h2 = (unsigned long long) (s2[0] - 'a' + 1);
		for (int i = 1; i < m; i++) {
			h2 = h2 * (unsigned long long) base + (unsigned long long) (s2[i] - 'a' + 1);
		}
		for (int l = 0, r = m - 1; r < len; l++, r++) {
			if (hash(l, r) == h2) {
				return r < n * k ? k : (k + 1);
			}
		}
		return -1;
	}

	static const int MAXN = 30001;

	inline static char s[MAXN];

	static const int base = 499;

	inline static unsigned long long pow[MAXN];

	inline static unsigned long long hashv[MAXN];

	static void build(int n) {
		pow[0] = 1;
		for (int i = 1; i < n; i++) {
			pow[i] = pow[i - 1] * (unsigned long long) base;
		}
		hashv[0] = (unsigned long long) (s[0] - 'a' + 1);
		for (int i = 1; i < n; i++) {
			hashv[i] = hashv[i - 1] * (unsigned long long) base + (unsigned long long) (s[i] - 'a' + 1);
		}
	}

	static unsigned long long hash(int l, int r) {
		unsigned long long ans = hashv[r];
		ans -= l == 0 ? 0ULL : (hashv[l - 1] * pow[r - l + 1]);
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	// 手测用：读 a、b，输出最小叠加次数
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string a, b;
	if (cin >> a >> b) {
		cout << Code04_RepeatedStringMatch::repeatedStringMatch(a, b) << '\n';
	}
	return 0;
}
#endif