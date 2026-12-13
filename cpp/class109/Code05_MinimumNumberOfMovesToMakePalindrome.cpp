// ============================================================
// 第 109 集【扩展】树状数组相关题目  ·  Code05_MinimumNumberOfMovesToMakePalindrome
// 题目：得到回文串的最少操作次数（LeetCode 2193）
//   每次可交换相邻两个字符，返回把 s 变成回文串的最少交换次数，
//   输入保证 s 一定能变成回文串。
// 题目链接：https://leetcode.cn/problems/minimum-number-of-moves-to-make-palindrome/
// 原文件  ：src/class109/Code05_MinimumNumberOfMovesToMakePalindrome.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MinimumNumberOfMovesToMakePalindrome.cpp -o Code05
// 注意    ：LeetCode 模式，提交时把类名改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 得到回文串的最少操作次数
// 给你一个只包含小写英文字母的字符串s
// 每一次操作可以选择s中两个相邻的字符进行交换
// 返回将s变成回文串的最少操作次数
// 输入数据会确保s一定能变成一个回文串
// 测试链接 : https://leetcode.cn/problems/minimum-number-of-moves-to-make-palindrome/

struct Code05_MinimumNumberOfMovesToMakePalindrome {
public:
	static const int MAXN = 2001;

	static const int MAXV = 26;

	inline static int n;

	inline static char s[MAXN];

	// 所有字符的位置列表
	inline static int endPos[MAXV];   // 原 Java 叫 end，避开 std::end
	inline static int pre[MAXN];

	// 树状数组
	inline static int tree[MAXN];

	// 归并分治
	inline static int arr[MAXN];
	inline static int help[MAXN];

	static void build() {
		fill(endPos, endPos + MAXV, 0);
		fill(arr + 1, arr + n + 1, 0);
		fill(tree + 1, tree + n + 1, 0);
		for (int i = 1; i <= n; i++) {
			add(i, 1);
		}
	}

	// 字符v把下标j加入列表
	static void push(int v, int j) {
		pre[j] = endPos[v];
		endPos[v] = j;
	}

	// 弹出当前v字符最后的下标
	static int pop(int v) {
		int ans = endPos[v];
		endPos[v] = pre[endPos[v]];
		return ans;
	}

	static int lowbit(int i) {
		return i & -i;
	}

	static void add(int i, int v) {
		while (i <= n) {
			tree[i] += v;
			i += lowbit(i);
		}
	}

	static int sum(int i) {
		int ans = 0;
		while (i > 0) {
			ans += tree[i];
			i -= lowbit(i);
		}
		return ans;
	}

	// 时间复杂度O(n * logn)
	static int minMovesToMakePalindrome(const string& str) {
		n = (int) str.size();
		for (int i = 0; i < n; i++) {
			s[i] = str[i];
		}
		build();
		for (int i = 0, j = 1; i < n; i++, j++) {
			push(s[i] - 'a', j);
		}
		// arr[i]记录每个位置的字符最终要去哪
		for (int i = 0, l = 1, r, k; i < n; i++, l++) {
			if (arr[l] == 0) {
				r = pop(s[i] - 'a');
				if (l < r) {
					k = sum(l);
					arr[l] = k;
					arr[r] = n - k + 1;
				} else {
					arr[l] = (1 + n) / 2;
				}
				add(r, -1);
			}
		}
		return number(1, n);
	}

	static int number(int l, int r) {
		if (l >= r) {
			return 0;
		}
		int m = (l + r) / 2;
		// C++ 的 + 求值顺序未指定，而 merge 依赖左右两半已经归并完，
		// 所以拆开写，保证顺序。
		int left = number(l, m);
		int right = number(m + 1, r);
		int cross = merge(l, m, r);
		return left + right + cross;
	}

	static int merge(int l, int m, int r) {
		int ans = 0;
		for (int i = m, j = r; i >= l; i--) {
			while (j >= m + 1 && arr[i] <= arr[j]) {
				j--;
			}
			ans += j - m;
		}
		int i = l;
		int a = l;
		int b = m + 1;
		while (a <= m && b <= r) {
			help[i++] = arr[a] <= arr[b] ? arr[a++] : arr[b++];
		}
		while (a <= m) {
			help[i++] = arr[a++];
		}
		while (b <= r) {
			help[i++] = arr[b++];
		}
		for (i = l; i <= r; i++) {
			arr[i] = help[i];
		}
		return ans;
	}

};

#ifndef NO_MAIN
// 手测用：读一行字符串，输出最少交换次数。
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string str;
	if (!(cin >> str)) {
		return 0;
	}
	cout << Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome(str) << '\n';
	return 0;
}
#endif