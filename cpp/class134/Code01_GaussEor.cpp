// ============================================================
// 第 134 集【扩展】高斯消元专题2-解决异或方程组  ·  Code01_GaussEor
// 题目：Square（HDU 5833）
//   长度为 n 的数组 arr，数字都是 long 类型的正数，每个数的质因子一定不超过 2000，
//   每个数最多挑选一次，至少要选一个数，问有多少种挑选方法使乘积是完全平方数，
//   答案对 1000000007 取模。1 <= n <= 300，1 <= arr[i] <= 10^18。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=5833
// 原文件  ：src/class134/Code01_GaussEor.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_GaussEor.cpp -o Code01
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_GaussEor {

	static const int MOD = 1000000007;

	static const int MAXV = 2000;

	static const int MAXN = 305;

	inline static long long arr[MAXN];

	inline static int mat[MAXN][MAXN];

	// 收集2000以内的质数，一共就303个，这是大于arr的个数的
	inline static int prime[MAXV + 1];

	// 2000以内质数的个数，一共就303个，这是大于arr的个数的
	inline static int cnt;

	// 埃氏筛需要
	inline static bool visit[MAXV + 1];

	// pow2[i] : 2的i次方 % MOD
	inline static int pow2[MAXN];

	inline static int n;

	static void prepare() {
		// 得到2000以内的质数
		// 如果不会就去看，讲解097，埃氏筛
		// 当然也可以用欧拉筛，也在讲解097
		for (int i = 2; i * i <= MAXV; i++) {
			if (!visit[i]) {
				for (int j = i * i; j <= MAXV; j += i) {
					visit[j] = true;
				}
			}
		}
		cnt = 0;
		for (int i = 2; i <= MAXV; i++) {
			if (!visit[i]) {
				prime[++cnt] = i;
			}
		}
		// 2的i次方%MOD的结果
		pow2[0] = 1;
		for (int i = 1; i < MAXN; i++) {
			pow2[i] = (int)((long long)pow2[i - 1] * 2 % MOD);
		}
	}

	static int compute() {
		for (int i = 1; i <= cnt; i++) {
			for (int j = 1; j <= cnt + 1; j++) {
				mat[i][j] = 0;
			}
		}
		long long cur;
		for (int i = 1; i <= n; i++) {
			cur = arr[i];
			for (int j = 1; j <= cnt && cur != 0; j++) {
				while (cur % prime[j] == 0) {
					mat[j][i] ^= 1;
					cur /= prime[j];
				}
			}
		}
		gauss(cnt);
		int main = 0; // 主元的数量
		for (int i = 1; i <= cnt; i++) {
			if (mat[i][i] == 1) {
				main++;
			}
		}
		// 影响每个主元的自由元们一旦确定
		// 那么该主元选和不选也就唯一确定了
		// 所以重点是自由元如何决策，n - main就是自由元的数量
		// 自由元之间一定相互独立，每个自由元都可以做出选和不选的决定
		// 所以一共是2的(n - main)次方种决策
		// 但是想象一下，如果所有自由元都不选，
		// mat值的部分(cnt+1列)全是0啊！那么意味着，所有主元也都不选
		// 但是题目要求至少要选一个数，所以不能出现自由元都不选的情况
		// 所以返回方法数-1
		// 能够分析的前提是对主元和自由元之间的关系有清晰的认识
		return pow2[n - main] - 1;
	}

	// 高斯消元解决异或方程组模版
	static void gauss(int n) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (j < i && mat[j][j] == 1) {
					continue;
				}
				if (mat[j][i] == 1) {
					swap(i, j);
					break;
				}
			}
			if (mat[i][i] == 1) {
				for (int j = 1; j <= n; j++) {
					if (i != j && mat[j][i] == 1) {
						for (int k = i; k <= n + 1; k++) {
							mat[j][k] ^= mat[i][k];
						}
					}
				}
			}
		}
	}

	// 原 Java 交换的是两个 int[] 行引用，这里交换整行内容，语义等价
	static void swap(int a, int b) {
		std::swap(mat[a], mat[b]);
	}
};

#ifndef NO_MAIN
int main() {
	Code01_GaussEor::prepare();
	// 题目会读取10^18范围内的long类型数字
	// Java 原版必须用 Kattio，因为 StreamTokenizer 会先变成 double 再转成 long
	// C++ 的 cin 读 long long 本身就是精确的，这里直接读即可
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int test;
	if (!(cin >> test)) {
		return 0;
	}
	for (int t = 1; t <= test; t++) {
		cin >> Code01_GaussEor::n;
		for (int i = 1; i <= Code01_GaussEor::n; i++) {
			cin >> Code01_GaussEor::arr[i];
		}
		cout << "Case #" << t << ":\n";
		cout << Code01_GaussEor::compute() << "\n";
	}
	return 0;
}
#endif