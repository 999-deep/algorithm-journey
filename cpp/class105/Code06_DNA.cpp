// ============================================================
// 第 105 集【扩展】字符串哈希原理、代码、题目详解  ·  Code06_DNA
// 题目：DNA（洛谷 P3763 [TJOI2017] DNA）
//   给定长 n 的源串 s 和长 m 的模式串 p，以及 k=3，
//   问 s 中有多少长度为 m 的子串，与 p 比较时最多有 k 个位置字符不同。
// 题目链接：https://www.luogu.com.cn/problem/P3763
// 原文件  ：src/class105/Code06_DNA.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_DNA.cpp -o Code06
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 根据匹配定义求匹配子串的数量
// 给定长为n的字符串s，以及长度为m的字符串p，还有一个正数k
// s'与s匹配的定义为，s'与s长度相同，且最多有k个位置字符不同
// 要求查找字符串s中有多少子串与字符串p匹配
// 测试链接 : https://www.luogu.com.cn/problem/P3763
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code06_DNA {

	public:
	static const int MAXN = 100001;

	static const int base = 499;

	inline static unsigned long long pow[MAXN];

	inline static unsigned long long hashs[MAXN];

	inline static unsigned long long hashp[MAXN];

	// s中有多少子串修改最多k个位置的字符就可以变成p
	// s长度为n，p长度为m，时间复杂度O(n * k * logm)
	static int compute(const string& s, const string& p, int k) {
		int n = (int) s.size();
		int m = (int) p.size();
		if (n < m) {
			return 0;
		}
		build(s, p);
		int ans = 0;
		for (int i = 0; i <= n - m; i++) {
			// s[i...i+m-1] -> m
			// p[0.....m-1]
			if (check(i, i + m - 1, k)) {
				ans++;
			}
		}
		return ans;
	}

	// s[l1...r1] 和 p[0...m-1] 取等长的两段
	// 返回这两段上字符不一样的位置是不是<=k个
	static bool check(int l1, int r1, int k) {
		int diff = 0;
		int l2 = 0;
		while (l1 <= r1 && diff <= k) {
			int l = 1;
			int r = r1 - l1 + 1;
			int m, len = 0;
			while (l <= r) {
				m = (l + r) / 2;
				if (same(l1, l2, m)) {
					len = m;
					l = m + 1;
				} else {
					r = m - 1;
				}
			}
			if (l1 + len <= r1) {
				diff++;
			}
			l1 += len + 1;
			l2 += len + 1;
		}
		return diff <= k;
	}

	static bool same(int l1, int l2, int len) {
		return hash(hashs, l1, l1 + len - 1) == hash(hashp, l2, l2 + len - 1);
	}

	static void build(const string& s, const string& p) {
		int n = (int) s.size();
		int m = (int) p.size();
		pow[0] = 1;
		for (int j = 1; j < MAXN; j++) {
			pow[j] = pow[j - 1] * (unsigned long long) base;
		}
		hashs[0] = (unsigned long long) (s[0] - 'a' + 1);
		for (int j = 1; j < n; j++) {
			hashs[j] = hashs[j - 1] * (unsigned long long) base + (unsigned long long) (s[j] - 'a' + 1);
		}
		hashp[0] = (unsigned long long) (p[0] - 'a' + 1);
		for (int j = 1; j < m; j++) {
			hashp[j] = hashp[j - 1] * (unsigned long long) base + (unsigned long long) (p[j] - 'a' + 1);
		}
	}

	static unsigned long long hash(const unsigned long long hash[], int l, int r) {
		unsigned long long ans = hash[r];
		ans -= l == 0 ? 0ULL : (hash[l - 1] * pow[r - l + 1]);
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	// 原版：第一行数据组数，之后每组两行 s、p，固定 k = 3
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) {
		return 0;
	}
	string s, p;
	for (int i = 0; i < n; i++) {
		cin >> s >> p;
		cout << Code06_DNA::compute(s, p, 3) << '\n';
	}
	return 0;
}
#endif