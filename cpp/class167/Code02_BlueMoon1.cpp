// 贪玩蓝月，java版 -> C++17版（一版：手写 FastReader + printf 输出）
// 每件装备都有特征值w和战斗力v，放装备的背包是一个双端队列，只有背包中的装备是可选的
// 给定数值p，接下来有m条操作，每种操作是如下五种类型中的一种
// 操作 IF x y : 背包前端加入一件特征值x、战斗力y的装备
// 操作 IG x y : 背包后端加入一件特征值x、战斗力y的装备
// 操作 DF     : 删除背包前端的装备
// 操作 DG     : 删除背包后端的装备
// 操作 QU x y : 选择装备的特征值累加和 % p，必须在[x, y]范围，打印最大战斗力，无方案打印-1
// 1 <= m <= 5 * 10^4    1 <= p <= 500
// 0 <= 每件装备特征值、每件装备战斗力 <= 10^9
// 测试链接 : https://loj.ac/p/6515

#include <cstdio>
#include <cstring>
#include <string>
#include <deque>
#include <array>
#include <algorithm>

const int MAXM = 50001;
const int MAXP = 501;
const int MAXT = 1000001;
const int DEEP = 20;
int m, p;

int op[MAXM];
int x[MAXM];
int y[MAXM];

// 背包<装备特征值%p、装备战斗力、装备出现时间点>
std::deque<std::array<int, 3>> knapsack;

// 时间轴线段树的区间上挂上生效的装备，(特征值 % p)记为w，战斗力记为v
int head[MAXM << 2];
int nxt[MAXT];
int tow[MAXT];
int tov[MAXT];
int cnt = 0;

// 动态规划表不考虑当前装备的状态，上一行的状态
long long pre[MAXP];
// 动态规划表考虑当前装备的状态，本行的状态，需要更新
long long dp[MAXP];
// 动态规划表的备份
long long backup[DEEP][MAXP];

// 答案
long long ans[MAXM];

// 读写工具类
const int BUF_SZ = 1 << 16;

struct FastReader {
	char buf[BUF_SZ];
	int ptr = 0, len = 0;

	bool hasNextByte() {
		if (ptr < len) {
			return true;
		}
		ptr = 0;
		len = (int) fread(buf, 1, BUF_SZ, stdin);
		return len > 0;
	}

	int readByte() {
		if (!hasNextByte()) {
			return -1;
		}
		return buf[ptr++];
	}

	int nextInt() {
		int num = 0;
		int b = readByte();
		while (b == ' ' || b == '\n' || b == '\r' || b == '\t') {
			b = readByte();
		}
		bool minus = false;
		if (b == '-') {
			minus = true;
			b = readByte();
		}
		while (!(b == ' ' || b == '\n' || b == '\r' || b == '\t') && b != -1) {
			num = num * 10 + (b - '0');
			b = readByte();
		}
		return minus ? -num : num;
	}

	std::string nextString() {
		int b = readByte();
		while (b == ' ' || b == '\n' || b == '\r' || b == '\t') {
			b = readByte();
		}
		std::string sb;
		while (!(b == ' ' || b == '\n' || b == '\r' || b == '\t') && b != -1) {
			sb.push_back((char) b);
			b = readByte();
		}
		return sb;
	}
};

FastReader in;

void init() {
	cnt = 0;
	std::fill(head, head + (MAXM << 2), 0);
	std::fill(pre, pre + MAXP, 0);
	std::fill(dp, dp + MAXP, 0);
	std::fill(ans, ans + MAXM, 0);
	for (int i = 0; i < DEEP; i++) {
		std::fill(backup[i], backup[i] + MAXP, 0);
	}
}

void clone(long long* a, long long* b) {
	for (int i = 0; i < p; i++) {
		a[i] = b[i];
	}
}

void addEdge(int i, int weight, int value) {
	nxt[++cnt] = head[i];
	tow[cnt] = weight;
	tov[cnt] = value;
	head[i] = cnt;
}

void add(int jobl, int jobr, int jobw, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		addEdge(i, jobw, jobv);
	} else {
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			add(jobl, jobr, jobw, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobw, jobv, mid + 1, r, i << 1 | 1);
		}
	}
}

void dfs(int l, int r, int i, int dep) {
	clone(backup[dep], dp);
	for (int e = head[i]; e > 0; e = nxt[e]) {
		int weight = tow[e];
		int value = tov[e];
		clone(pre, dp);
		for (int j = 0; j < p; j++) {
			if (pre[j] != -1) {
				dp[(j + weight) % p] = std::max(dp[(j + weight) % p], pre[j] + value);
			}
		}
	}
	if (l == r) {
		if (op[l] == 5) {
			long long ret = -1;
			for (int j = x[l]; j <= y[l]; j++) {
				ret = std::max(ret, dp[j]);
			}
			ans[l] = ret;
		}
	} else {
		int mid = (l + r) >> 1;
		dfs(l, mid, i << 1, dep + 1);
		dfs(mid + 1, r, i << 1 | 1, dep + 1);
	}
	clone(dp, backup[dep]);
}

void prepare() {
	for (int i = 1; i <= m; i++) {
		if (op[i] == 1) {
			knapsack.push_front({x[i] % p, y[i], i});
		} else if (op[i] == 2) {
			knapsack.push_back({x[i] % p, y[i], i});
		} else if (op[i] == 3) {
			std::array<int, 3> equip = knapsack.front();
			knapsack.pop_front();
			add(equip[2], i - 1, equip[0], equip[1], 1, m, 1);
		} else if (op[i] == 4) {
			std::array<int, 3> equip = knapsack.back();
			knapsack.pop_back();
			add(equip[2], i - 1, equip[0], equip[1], 1, m, 1);
		}
	}
	while (!knapsack.empty()) {
		std::array<int, 3> equip = knapsack.front();
		knapsack.pop_front();
		add(equip[2], m, equip[0], equip[1], 1, m, 1);
	}
	for (int i = 0; i < p; i++) {
		dp[i] = -1;
	}
	dp[0] = 0;
}

#ifndef NO_MAIN
int main() {
	init();
	in.nextInt();
	m = in.nextInt();
	p = in.nextInt();
	for (int i = 1; i <= m; i++) {
		std::string t = in.nextString();
		if (t == "IF") {
			op[i] = 1;
			x[i] = in.nextInt();
			y[i] = in.nextInt();
		} else if (t == "IG") {
			op[i] = 2;
			x[i] = in.nextInt();
			y[i] = in.nextInt();
		} else if (t == "DF") {
			op[i] = 3;
		} else if (t == "DG") {
			op[i] = 4;
		} else {
			op[i] = 5;
			x[i] = in.nextInt();
			y[i] = in.nextInt();
		}
	}
	prepare();
	dfs(1, m, 1, 1);
	for (int i = 1; i <= m; i++) {
		if (op[i] == 5) {
			printf("%lld\n", ans[i]);
		}
	}
	return 0;
}

#endif
