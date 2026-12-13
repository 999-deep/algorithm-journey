// ============================================================
// 第 105 集【扩展】字符串哈希原理、代码、题目详解  ·  Code03_SubstringHash
// 题目：找出字符串中第一个匹配项的下标（LeetCode 28，即实现 strStr）
//   在 haystack 里找 needle 第一次出现的位置，找不到返回 -1。
// 题目链接：https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/
// 原文件  ：src/class105/Code03_SubstringHash.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SubstringHash.cpp -o Code03
// 提交 LeetCode 时把类名改成 Solution（原版是 public class，方法 strStr）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 字符串哈希得到子串哈希
// 利用字符串哈希的便利性替代KMP算法
// 测试链接 : https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/
//
// 注意：原 Java 里数组叫 hash、方法也叫 hash，Java 允许字段和方法同名；
// C++ 同一个类里成员变量和成员函数不能同名，否则报
// "declaration of 'hash' as member function conflicts with field"。
// 所以这里只把「哈希值数组」改名为 hashv，方法 hash(l, r) 的名字原样保留，
// 下面这段原理注释里的 hash[i] 就对应本文件的 hashv[i]。

struct Code03_SubstringHash {

	public:
	static int strStr(const string& str1, const string& str2) {
		const char* s1 = str1.c_str();
		const char* s2 = str2.c_str();
		int n = (int) str1.size();
		int m = (int) str2.size();
		build(s1, n);
		unsigned long long h2 = (unsigned long long) (s2[0] - 'a' + 1);
		for (int i = 1; i < m; i++) {
			h2 = h2 * (unsigned long long) base + (unsigned long long) (s2[i] - 'a' + 1);
		}
		for (int l = 0, r = m - 1; r < n; l++, r++) {
			if (hash(l, r) == h2) {
				return l;
			}
		}
		return -1;
	}

	// 如下代码是字符串哈希的原理和模版
	// 比如，base = 499, 也就是课上说的选择的质数进制
	// 再比如字符串s如下
	// " c a b e f "
	//   0 1 2 3 4
	// hash[0] = 3 * base的0次方
	// hash[1] = 3 * base的1次方 + 1 * base的0次方
	// hash[2] = 3 * base的2次方 + 1 * base的1次方 + 2 * base的0次方
	// hash[3] = 3 * base的3次方 + 1 * base的2次方 + 2 * base的1次方 + 5 * base的0次方
	// hash[4] = 3 * base的4次方 + 1 * base的3次方 + 2 * base的2次方 + 5 * base的1次方 + 6 *
	// base的0次方
	// hash[i] = hash[i-1] * base + s[i] - 'a' + 1，就是上面说的意思
	// 想计算子串"be"的哈希值 -> 2 * base的1次方 + 5 * base的0次方
	// 子串"be"的哈希值 = hash[3] - hash[1] * base的2次方(子串"be"的长度次方)
	// hash[1] = 3 * base的1次方 + 1 * base的0次方
	// hash[1] * base的2次方 = 3 * base的3次方 + 1 * base的2次方
	// hash[3] = 3 * base的3次方 + 1 * base的2次方 + 2 * base的1次方 + 5 * base的0次方
	// hash[3] - hash[1] * base的2次方 = 2 * base的1次方 + 5 * base的0次方
	// 这样就得到子串"be"的哈希值了
	// 子串s[l...r]的哈希值 = hash[r] - hash[l-1] * base的(r-l+1)次方，就是上面说的意思
	static const int MAXN = 100005;

	static const int base = 499;

	inline static unsigned long long pow[MAXN];

	inline static unsigned long long hashv[MAXN];

	static void build(const char* s, int n) {
		pow[0] = 1;
		for (int i = 1; i < n; i++) {
			pow[i] = pow[i - 1] * (unsigned long long) base;
		}
		hashv[0] = (unsigned long long) (s[0] - 'a' + 1);
		for (int i = 1; i < n; i++) {
			hashv[i] = hashv[i - 1] * (unsigned long long) base + (unsigned long long) (s[i] - 'a' + 1);
		}
	}

	// 返回s[l...r]的哈希值
	static unsigned long long hash(int l, int r) {
		unsigned long long ans = hashv[r];
		if (l > 0) {
			ans -= hashv[l - 1] * pow[r - l + 1];
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	// 手测用：读两行 haystack、needle，输出首次匹配下标
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string a, b;
	if (cin >> a >> b) {
		cout << Code03_SubstringHash::strStr(a, b) << '\n';
	}
	return 0;
}
#endif