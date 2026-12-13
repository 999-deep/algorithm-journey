// ============================================================
// 第 113 集【扩展】线段树专题4-线段树解决区间合并的问题  ·  Code02_LongestAlternateSubstring
// 题目：最长LR交替子串（洛谷 P6492 [COCI2010-2011#6] STEP）
//   长度 n 的串初始全为 'L'，每次把某一位 L/R 互换，
//   每次修改后输出全串中最长的 LRLR... / RLRL... 交替子串长度。
// 题目链接：https://www.luogu.com.cn/problem/P6492
// 原文件  ：src/class113/Code02_LongestAlternateSubstring.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LongestAlternateSubstring.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长LR交替子串
// 给定一个长度为n的字符串，一开始字符串中全是'L'字符
// 有q次修改，每次指定一个位置i
// 如果i位置是'L'字符那么改成'R'字符
// 如果i位置是'R'字符那么改成'L'字符
// 如果一个子串是两种字符不停交替出现的样子，也就是LRLR... 或者RLRL...
// 那么说这个子串是有效子串
// 每次修改后，都打印当前整个字符串中最长交替子串的长度
// 测试链接 : https://www.luogu.com.cn/problem/P6492
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code02_LongestAlternateSubstring {

	static const int MAXN = 200001;

	// 原始数组
	inline static int arr[MAXN];

	// 交替最长子串长度
	inline static int len[MAXN << 2];

	// 交替最长前缀长度
	inline static int pre[MAXN << 2];

	// 交替最长后缀长度
	inline static int suf[MAXN << 2];

	static void up(int l, int r, int i) {
		len[i] = max(len[i << 1], len[i << 1 | 1]);
		pre[i] = pre[i << 1];
		suf[i] = suf[i << 1 | 1];
		int mid = (l + r) >> 1;
		int ln = mid - l + 1;
		int rn = r - mid;
		if (arr[mid] != arr[mid + 1]) {
			len[i] = max(len[i], suf[i << 1] + pre[i << 1 | 1]);
			if (len[i << 1] == ln) {
				pre[i] = ln + pre[i << 1 | 1];
			}
			if (len[i << 1 | 1] == rn) {
				suf[i] = rn + suf[i << 1];
			}
		}
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			len[i] = 1;
			pre[i] = 1;
			suf[i] = 1;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(l, r, i);
		}
	}

	static void reverse(int jobi, int l, int r, int i) {
		if (l == r) {
			arr[jobi] ^= 1;
		} else {
			int mid = (l + r) >> 1;
			if (jobi <= mid) {
				reverse(jobi, l, mid, i << 1);
			} else {
				reverse(jobi, mid + 1, r, i << 1 | 1);
			}
			up(l, r, i);
		}
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, q;
	if (!(cin >> n >> q)) {
		return 0;
	}
	Code02_LongestAlternateSubstring::build(1, n, 1);
	for (int i = 1, index; i <= q; i++) {
		cin >> index;
		Code02_LongestAlternateSubstring::reverse(index, 1, n, 1);
		cout << Code02_LongestAlternateSubstring::len[1] << '\n';
	}
	return 0;
}
#endif