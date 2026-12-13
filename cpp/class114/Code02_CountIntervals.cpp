// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值  ·  Code02_CountIntervals
// 题目：统计区间中的整数数目（LeetCode 2276）
//   初始全 0，add(l,r) 把 [l,r] 全置 1，count() 返回整个范围 1 的个数；
//   值域 1~10^9，add/count 共调用 10^5 次。
// 题目链接：https://leetcode.cn/problems/count-integers-in-intervals/
// 原文件  ：src/class114/Code02_CountIntervals.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CountIntervals.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把内层 struct CountIntervals 改名成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 统计区间中的整数数目
// 实现CountIntervals类的如下三个方法
// 1) CountIntervals() : 初始化
// 2) void add(int l, int r) : 把[l, r]范围上的数字都设置成1
// 3) int count() : 返回整个区间有多少个1
// CountIntervals类需要支持1 ~ 10^9范围
// 调用add和count方法总共10^5次
// 测试链接 : https://leetcode.cn/problems/count-integers-in-intervals/

// 保留原 Java 外层类名；真正提交给 LeetCode 的是内层的 CountIntervals
struct Code02_CountIntervals {

	// 开点线段树的实现
	// 为了所有语言的同学都容易改出来
	// 选择用静态空间的方式实现
	// 该方法的打败比例不高但是非常好想
	// 有兴趣的同学可以研究其他做法
	struct CountIntervals {

		// 支持的最大范围
		inline static int n = 1000000000;

		// 空间大小定成这个值是实验的结果
		static const int LIMIT = 700001;

		inline static int left_[LIMIT];

		inline static int right_[LIMIT];

		inline static int sum[LIMIT];

		inline static int cnt = 1;

		CountIntervals() {
			for (int i = 1; i <= cnt; i++) {
				left_[i] = 0;
				right_[i] = 0;
				sum[i] = 0;
			}
			cnt = 1;
		}

		static void up(int h, int l, int r) {
			sum[h] = sum[l] + sum[r];
		}

		// 这个题的特殊性在于，只有改1的操作，没有改0的操作
		// 理解这个就可以分析出不需要懒更新机制，原因有两个
		// 1) 查询操作永远查的是整个范围1的数量，不会有小范围的查询，每次都返回sum[1]
		//    这意味着只要能把sum[1]更新正确即可，up函数可以保证这一点
		// 2) 一个范围已经全是1，那以后都会是1，没有必要把全是1的懒更新信息向下传递
		// 这个函数的功能比线段树能做到的范围修改功能简单很多
		// 功能有阉割就意味着存在优化的点
		static void setOne(int jobl, int jobr, int l, int r, int i) {
			if (sum[i] == r - l + 1) {
				return;
			}
			if (jobl <= l && r <= jobr) {
				sum[i] = r - l + 1;
			} else {
				int mid = (l + r) >> 1;
				if (jobl <= mid) {
					if (left_[i] == 0) {
						left_[i] = ++cnt;
					}
					setOne(jobl, jobr, l, mid, left_[i]);
				}
				if (jobr > mid) {
					if (right_[i] == 0) {
						right_[i] = ++cnt;
					}
					setOne(jobl, jobr, mid + 1, r, right_[i]);
				}
				up(i, left_[i], right_[i]);
			}
		}

		// 注意：原 Java 里参数就叫 left / right，把静态数组 left[] 遮住了。
		// C++ 里为了不和数组名混淆（也避免和 std::left 撞），数组改成 left_ / right_，
		// 参数名保持原来的 left / right。
		void add(int left, int right) {
			setOne(left, right, 1, n, 1);
		}

		int count() {
			return sum[1];
		}
	};
};

#ifndef NO_MAIN
// LeetCode 模式没有 main。这里给一个本地验证用的入口，方便直接跑：
// 第一行 q，之后 q 行 "1 l r" 表示 add，"2" 表示 count。
int main() {
	int q;
	if (scanf("%d", &q) != 1) {
		return 0;
	}
	Code02_CountIntervals::CountIntervals obj;
	for (int i = 0; i < q; i++) {
		int op;
		scanf("%d", &op);
		if (op == 1) {
			int l, r;
			scanf("%d %d", &l, &r);
			obj.add(l, r);
		} else {
			printf("%d\n", obj.count());
		}
	}
	return 0;
}
#endif