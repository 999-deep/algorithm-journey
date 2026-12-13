// ============================================================
// 第 105 集【扩展】字符串哈希原理、代码、题目详解  ·  Code01_DifferentStrings
// 题目：统计有多少个不同的字符串（洛谷 P3370）
//   给定 n 个字符串（只含数字、大写、小写字母），统计其中不同字符串的个数。
// 题目链接：https://www.luogu.com.cn/problem/P3370
// 原文件  ：src/class105/Code01_DifferentStrings.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DifferentStrings.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 统计有多少个不同的字符串
// 测试链接 : https://www.luogu.com.cn/problem/P3370
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code01_DifferentStrings {

	public:
	static const int MAXN = 10001;

	static const int base = 499;

	// Java 的 long 自然溢出就是按 2 的 64 次方取模，是定义好的行为；
	// C++ 里只有无符号整数的回绕有定义，有符号 long long 溢出是 UB。
	// 所以这里必须用 unsigned long long 来原样复刻 Java 的 long 自然溢出。
	inline static unsigned long long nums[MAXN];

	inline static int n = 0;

	static unsigned long long value(const string& s) {
		unsigned long long ans = (unsigned long long) v(s[0]);
		for (int i = 1; i < (int) s.size(); i++) {
			ans = ans * (unsigned long long) base + (unsigned long long) v(s[i]);
		}
		return ans;
	}

	// 数字 + 大写 + 小写
	// '0' -> 1
	// '1' -> 2
	// ...
	// '9' -> 10
	// 'A' -> 11
	// 'B' -> 12
	// ...
	// 'Z' -> 36
	// 'a' -> 37
	// ...
	// 'z' -> 62
	static int v(char c) {
		if (c >= '0' && c <= '9') {
			return c - '0' + 1;
		} else if (c >= 'A' && c <= 'Z') {
			return c - 'A' + 11;
		} else {
			return c - 'a' + 37;
		}
	}

	static int cnt() {
		// 原版 Arrays.sort(nums, 0, n)，C++ 用 sort(nums, nums + n)
		sort(nums, nums + n);
		int ans = 1;
		for (int i = 1; i < n; i++) {
			if (nums[i] != nums[i - 1]) {
				ans++;
			}
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	// 原版 BufferedReader / PrintWriter，C++ 用关同步的 cin / cout
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int nn;
	if (!(cin >> nn)) {
		return 0;
	}
	Code01_DifferentStrings::n = nn;
	for (int i = 0; i < nn; i++) {
		string s;
		cin >> s;
		Code01_DifferentStrings::nums[i] = Code01_DifferentStrings::value(s);
	}
	cout << Code01_DifferentStrings::cnt() << '\n';
	return 0;
}
#endif