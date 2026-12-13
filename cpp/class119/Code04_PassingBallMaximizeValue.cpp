// ============================================================
// 第 119 集【扩展】树上问题专题2-树上倍增和LCA-下  ·  Code04_PassingBallMaximizeValue
// 题目：在传球游戏中最大化函数值（LeetCode 2836）
//   n 名玩家排成传球关系 receiver[i]，球恰好传 k 次；选起点 x 使
//   f(x)=x+receiver[x]+receiver[receiver[x]]+…（共 k+1 项）最大。
// 题目链接：https://leetcode.cn/problems/maximize-value-of-function-in-a-ball-passing-game/
// 原文件  ：src/class119/Code04_PassingBallMaximizeValue.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PassingBallMaximizeValue.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 在传球游戏中最大化函数值
// 给定一个长度为n的数组receiver和一个整数k
// 总共有n名玩家，编号0 ~ n-1，这些玩家在玩一个传球游戏
// receiver[i]表示编号为i的玩家会传球给下一个人的编号
// 玩家可以传球给自己，也就是说receiver[i]可能等于i
// 你需要选择一名开始玩家，然后开始传球，球会被传恰好k次
// 如果选择编号为x的玩家作为开始玩家
// 函数f(x)表示从x玩家开始，k次传球内所有接触过球的玩家编号之和
// 如果某位玩家多次触球，则累加多次
// f(x) = x + receiver[x] + receiver[receiver[x]] + ...
// 你的任务时选择开始玩家x，目的是最大化f(x)，返回函数的最大值
// 测试链接 : https://leetcode.cn/problems/maximize-value-of-function-in-a-ball-passing-game/

struct Code04_PassingBallMaximizeValue {

	static const int MAXN = 100001;

	static const int LIMIT = 34;

	inline static int power;

	// 给定k的二进制位上有几个1
	inline static int m;

	// 收集k的二进制上哪些位有1
	inline static int kbits[LIMIT];

	inline static int stjump[MAXN][LIMIT];

	inline static long long stsum[MAXN][LIMIT];

	static void build(long long k) {
		power = 0;
		while ((1LL << power) <= (k >> 1)) {
			power++;
		}
		m = 0;
		for (int p = power; p >= 0; p--) {
			if ((1LL << p) <= k) {
				kbits[m++] = p;
				k -= 1LL << p;
			}
		}
	}

	// 该方法是树上倍增的解法
	// 打败比例很一般但是非常好想
	// 这个题最优解来自对基环树的分析
	// 后面的课会安排基环树的内容
	static long long getMaxFunctionValue(vector<int> &receiver, long long k) {
		build(k);
		int n = receiver.size();
		for (int i = 0; i < n; i++) {
			stjump[i][0] = receiver[i];
			stsum[i][0] = receiver[i];
		}
		for (int p = 1; p <= power; p++) {
			for (int i = 0; i < n; i++) {
				stjump[i][p] = stjump[stjump[i][p - 1]][p - 1];
				stsum[i][p] = stsum[i][p - 1] + stsum[stjump[i][p - 1]][p - 1];
			}
		}
		long long sum, ans = 0;
		for (int i = 0, cur; i < n; i++) {
			cur = i;
			sum = i;
			for (int j = 0; j < m; j++) {
				sum += stsum[cur][kbits[j]];
				cur = stjump[cur][kbits[j]];
			}
			ans = max(ans, sum);
		}
		return ans;
	}

};

// 本题是 LeetCode 模式，原 java 没有 main，这里也不提供 main