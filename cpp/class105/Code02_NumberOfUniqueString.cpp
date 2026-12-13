// ============================================================
// 第 105 集【扩展】字符串哈希原理、代码、题目详解  ·  Code02_NumberOfUniqueString
// 题目：独特子串的数量（LeetCode 2168）
//   给定只由数字组成的字符串 s，返回 s 中「独特子串」的个数。
//   独特子串：子串里每个出现的数字，出现频率都相同。
// 题目链接：https://leetcode.cn/problems/unique-substrings-with-equal-digit-frequency/
// 原文件  ：src/class105/Code02_NumberOfUniqueString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NumberOfUniqueString.cpp -o Code02
// 提交 LeetCode 时把类名改成 Solution（原版是 public class，方法 equalDigitFrequency）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 独特子串的数量
// 给你一个由数字组成的字符串s
// 返回s中独特子字符串数量
// 其中的每一个数字出现的频率都相同
// 测试链接 : https://leetcode.cn/problems/unique-substrings-with-equal-digit-frequency/

struct Code02_NumberOfUniqueString {

	// 枚举每个左端点，右端点往右扩，边扩边维护词频和哈希值，O(n^2)
	static int equalDigitFrequency(const string& str) {
		unsigned long long base = 499;
		const char* s = str.c_str();
		int n = (int) str.size();
		unordered_set<unsigned long long> set;
		int cnt[10];
		for (int i = 0; i < n; i++) {
			memset(cnt, 0, sizeof(cnt));
			unsigned long long hashCode = 0;
			int curVal = 0, maxCnt = 0, maxCntKinds = 0, allKinds = 0;
			for (int j = i; j < n; j++) {
				curVal = s[j] - '0';
				hashCode = hashCode * base + curVal + 1;
				cnt[curVal]++;
				if (cnt[curVal] == 1) {
					allKinds++;
				}
				if (cnt[curVal] > maxCnt) {
					maxCnt = cnt[curVal];
					maxCntKinds = 1;
				} else if (cnt[curVal] == maxCnt) {
					maxCntKinds++;
				}
				if (maxCntKinds == allKinds) {
					set.insert(hashCode);
				}
			}
		}
		return (int) set.size();
	}

};

#ifndef NO_MAIN
int main() {
	// 手测用：读一个数字串，输出独特子串数量
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (cin >> s) {
		cout << Code02_NumberOfUniqueString::equalDigitFrequency(s) << '\n';
	}
	return 0;
}
#endif