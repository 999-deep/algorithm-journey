// ============================================================
// 第 105 集【扩展】字符串哈希原理、代码、题目详解  ·  Code05_ConcatenationAllWords
// 题目：串联所有单词的子串（LeetCode 30）
//   给定 s 和长度都相同的单词数组 words，返回 s 中所有「words 某个排列的拼接」
//   作为子串出现的起始下标。
// 题目链接：https://leetcode.cn/problems/substring-with-concatenation-of-all-words/
// 原文件  ：src/class105/Code05_ConcatenationAllWords.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ConcatenationAllWords.cpp -o Code05
// 提交 LeetCode 时把类名改成 Solution（原版是 public class，方法 findSubstring）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 串联所有单词的子串
// 给定一个字符串s和一个字符串数组words
// words中所有字符串长度相同
// s中的串联子串是指一个包含 words中所有字符串以任意顺序排列连接起来的子串
// 例如words = { "ab","cd","ef" }
// 那么"abcdef"、"abefcd"、"cdabef"、"cdefab"、"efabcd"、"efcdab"都是串联子串。
// "acdbef"不是串联子串，因为他不是任何words排列的连接
// 返回所有串联子串在s中的开始索引
// 你可以以任意顺序返回答案
// 测试链接 : https://leetcode.cn/problems/substring-with-concatenation-of-all-words/
//
// 同 Code03：数组 hash 与方法 hash 同名会被 C++ 拒绝，数组改名 hashv。
//
// 如果s的长度为n，words里所有单词的总长度为m
// 时间复杂度O(n + m)，最优解的时间复杂度与单词个数、单词长度是无关的
// 所有题解都没有做到这个复杂度的
// 虽然这个做法打败比例没有到100%，但那是因为测试数据量不够大
// 所以最优解的时间复杂度优势没有体现出来
// 这个方法绝对是最优解，只有同余分组 + 字符串哈希，时间复杂度才能到最优

struct Code05_ConcatenationAllWords {

	public:
	// 等价于 Java 的 map.getOrDefault(k, 0)，但不往表里插 0
	static int getOrDefault(const unordered_map<unsigned long long, int>& m, unsigned long long k) {
		auto it = m.find(k);
		return it == m.end() ? 0 : it->second;
	}

	static vector<int> findSubstring(const string& s, const vector<string>& words) {
		vector<int> ans;
		if (s.empty() || words.empty()) {
			return ans;
		}
		// words的词频表
		unordered_map<unsigned long long, int> map;
		for (const string& key : words) {
			unsigned long long v = hash(key);
			map[v] = getOrDefault(map, v) + 1;
		}
		build(s);
		int n = (int) s.size();
		int wordLen = (int) words[0].size();
		int wordNum = (int) words.size();
		int allLen = wordLen * wordNum;
		// 窗口的词频表
		unordered_map<unsigned long long, int> window;
		for (int init = 0; init < wordLen && init + allLen <= n; init++) { // 同余分组
			// init是当前组的首个开头
			int debt = wordNum;
			// 建立起窗口
			for (int l = init, r = init + wordLen, part = 0; part < wordNum; l += wordLen, r += wordLen, part++) {
				unsigned long long cur = hash(l, r);
				window[cur] = getOrDefault(window, cur) + 1;
				if (window[cur] <= getOrDefault(map, cur)) {
					debt--;
				}
			}
			if (debt == 0) {
				ans.push_back(init);
			}
			// 接下来窗口进一个、出一个
			for (int l1 = init, r1 = init + wordLen, l2 = init + allLen,
					r2 = init + allLen + wordLen; r2 <= n; l1 += wordLen, r1 += wordLen, l2 += wordLen, r2 += wordLen) {
				unsigned long long out = hash(l1, r1);
				unsigned long long in = hash(l2, r2);
				window[out] = getOrDefault(window, out) - 1;
				if (window[out] < getOrDefault(map, out)) {
					debt++;
				}
				window[in] = getOrDefault(window, in) + 1;
				if (window[in] <= getOrDefault(map, in)) {
					debt--;
				}
				if (debt == 0) {
					ans.push_back(r1);
				}
			}
			window.clear();
		}
		return ans;
	}

	static const int MAXN = 10001;

	static const int base = 499;

	inline static unsigned long long pow[MAXN];

	inline static unsigned long long hashv[MAXN];

	static void build(const string& str) {
		pow[0] = 1;
		for (int j = 1; j < MAXN; j++) {
			pow[j] = pow[j - 1] * (unsigned long long) base;
		}
		hashv[0] = (unsigned long long) (str[0] - 'a' + 1);
		for (int j = 1; j < (int) str.size(); j++) {
			hashv[j] = hashv[j - 1] * (unsigned long long) base + (unsigned long long) (str[j] - 'a' + 1);
		}
	}

	// 范围是s[l,r)，左闭右开
	static unsigned long long hash(int l, int r) {
		unsigned long long ans = hashv[r - 1];
		ans -= l == 0 ? 0ULL : (hashv[l - 1] * pow[r - l]);
		return ans;
	}

	// 计算一个字符串的哈希值
	static unsigned long long hash(const string& str) {
		if (str.empty()) {
			return 0;
		}
		int n = (int) str.size();
		unsigned long long ans = (unsigned long long) (str[0] - 'a' + 1);
		for (int j = 1; j < n; j++) {
			ans = ans * (unsigned long long) base + (unsigned long long) (str[j] - 'a' + 1);
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	// 手测用：第一行 s，第二行单词个数，之后每行一个单词
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (!(cin >> s)) {
		return 0;
	}
	int k;
	cin >> k;
	vector<string> words(k);
	for (int i = 0; i < k; i++) {
		cin >> words[i];
	}
	vector<int> ans = Code05_ConcatenationAllWords::findSubstring(s, words);
	for (int i = 0; i < (int) ans.size(); i++) {
		if (i) cout << ' ';
		cout << ans[i];
	}
	cout << '\n';
	return 0;
}
#endif