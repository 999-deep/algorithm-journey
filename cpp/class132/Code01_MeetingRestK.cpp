// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code01_MeetingRestK
// 题目：休息k分钟最大会议和
//   长度为 n 的数组 arr 表示从早到晚发生的会议，各自召开的分钟数。
//   选择一个会议参加之后，必须休息 k 分钟（休息期间的会议全部错过），
//   返回能参加的会议时长最大累加和。
// 题目链接：无（来自真实大厂笔试，对数器验证）
// 原文件  ：src/class132/Code01_MeetingRestK.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MeetingRestK.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MeetingRestK {

	// 不减少枚举的可能性
	// 时间复杂度O(n^2)
	static long long best1(const vector<int>& arr, int k) {
		int n = (int)arr.size();
		vector<long long> dp(n + 1, 0);
		for (int i = n - 1, j; i >= 0; i--) {
			long long sum = 0;
			// 从 i+1 开始攒休息时间，攒够 k 分钟为止
			for (j = i + 1; j < n && sum < k; j++) {
				sum += arr[j];
			}
			dp[i] = std::max(dp[i + 1], dp[j] + arr[i]);
		}
		return dp[0];
	}

	// 利用预处理结构减少枚举的可能性
	// 时间复杂度O(n)
	static long long best2(const vector<int>& arr, int k) {
		int n = (int)arr.size();
		vector<int> jump(n);
		// 窗口[l...r)，左闭右开，sum是窗口累加和
		// jump[i] : 参加 i 号会议后，第一个还能参加的会议下标
		for (int i = 0, l = 1, r = 1, sum = 0; i < n - 1; i++, l++) {
			while (r < n && sum < k) {
				sum += arr[r++];
			}
			jump[i] = r;
			sum -= arr[l];
		}
		jump[n - 1] = n;
		vector<long long> dp(n + 1, 0);
		for (int i = n - 1; i >= 0; i--) {
			dp[i] = std::max(dp[i + 1], dp[jump[i]] + arr[i]);
		}
		return dp[0];
	}

	// 为了测试
	static vector<int> randomArray(int n, int v) {
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = (int)(std::rand() % v) + 1;
		}
		return arr;
	}

	// 原 Java 的 main 本身就是对数器，这里原样保留
	static void testMain() {
		int n = 1000;
		int v = 3000;
		int testTime = 10000;
		cout << "测试开始" << "\n";
		for (int i = 1; i <= testTime; i++) {
			int size = (std::rand() % n) + 1;
			vector<int> arr = randomArray(size, v);
			int k = (std::rand() % v) + 1;
			long long ans1 = best1(arr, k);
			long long ans2 = best2(arr, k);
			if (ans1 != ans2) {
				cout << "出错了!" << "\n";
			}
		}
		cout << "测试结束" << "\n";
	}
};

#ifndef NO_MAIN
int main() {
	Code01_MeetingRestK::testMain();
	return 0;
}
#endif