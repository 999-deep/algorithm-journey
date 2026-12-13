// ============================================================
// 第 129 集【扩展】动态规划优化专题3-倍增优化  ·  Code01_MaximumNumberOfEvents
// 题目：参加会议II
//   n 个会议，每个会议有开始时间、结束时间、收益；同一时间只能参加一个会议，
//   最多参加 k 个，且前一个会议的结束时间不能等于后一个会议的开始时间（结束日包含在会议内），
//   返回能获得的最大收益和。
// 题目链接：https://leetcode.cn/problems/maximum-number-of-events-that-can-be-attended-ii/
// 原文件  ：src/class129/Code01_MaximumNumberOfEvents.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximumNumberOfEvents.cpp -o Code01
// 提交 LeetCode 时把结构体名改成 Solution（方法名 maxValue 不变）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MaximumNumberOfEvents {

	// events[i][0] : 开始时间
	// events[i][1] : 结束时间
	// events[i][2] : 收益
	static int maxValue(vector<vector<int>>& events, int k) {
		int n = (int)events.size();
		// 按结束时间排序，等价于 Arrays.sort(events, (a, b) -> a[1] - b[1])
		sort(events.begin(), events.end(), [](const vector<int>& a, const vector<int>& b) {
			return a[1] < b[1];
		});
		// dp[i][j] : 0..i范围上最多选j个会议召开，最大收益是多少
		vector<vector<int>> dp(n, vector<int>(k + 1, 0));
		for (int j = 1; j <= k; j++) {
			dp[0][j] = events[0][2];
		}
		for (int i = 1, pre; i < n; i++) {
			pre = find(events, i - 1, events[i][0]);
			for (int j = 1; j <= k; j++) {
				dp[i][j] = max(dp[i - 1][j], (pre == -1 ? 0 : dp[pre][j - 1]) + events[i][2]);
			}
		}
		return dp[n - 1][k];
	}

	// 0...i范围上的会议，根据结束日期排序了
	// 找到结束时间<s，最右的会议编号
	// 如果不存在这样的会议返回-1
	static int find(const vector<vector<int>>& events, int i, int s) {
		int l = 0, r = i, mid;
		int ans = -1;
		while (l <= r) {
			mid = (l + r) / 2;
			if (events[mid][1] < s) {
				ans = mid;
				l = mid + 1;
			} else {
				r = mid - 1;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main；这里给一个手工读入的测试入口
int main() {
	int n, k;
	if (!(cin >> n >> k)) return 0;
	vector<vector<int>> events(n, vector<int>(3));
	for (int i = 0; i < n; i++) {
		cin >> events[i][0] >> events[i][1] >> events[i][2];
	}
	cout << Code01_MaximumNumberOfEvents::maxValue(events, k) << "\n";
	return 0;
}
#endif