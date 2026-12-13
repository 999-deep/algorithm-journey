// 节点池实测：P3380 树状数组套线段树（Code04_IndexWithSegment1.cpp）
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-function -o pool3380i.exe pool3380i.cpp

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <climits>
#include <algorithm>

#define NO_MAIN
#include "Code04_IndexWithSegment1.cpp"
#undef NO_MAIN

static uint64_t st = 0x13198A2E03707344ULL;

static int ri(int lo, int hi) {
	st ^= st << 7;
	st ^= st >> 9;
	return lo + (int) (st % (uint64_t) (hi - lo + 1));
}

int main() {
	n = 200000;
	m = 200000;
	for (int i = 1; i <= n; i++) {
		arr[i] = ri(0, 100000000);
	}
	for (int i = 1; i <= m; i++) {
		int t = ri(1, 5);
		ques[i][0] = t;
		ques[i][1] = ri(1, n);
		if (t == 3) {
			ques[i][2] = ri(0, 100000000);
		} else {
			ques[i][2] = n; // 查询全走到右端点，最费节点
			ques[i][3] = (t == 2) ? ri(1, n) : ri(0, 100000000);
		}
	}
	std::printf("3380(index+segment) setup...\n");
	std::fflush(stdout);
	prepare();
	for (int i = 1; i <= m; i++) {
		int t = ques[i][0];
		if (t == 3) {
			update(ques[i][1], ques[i][2]);
		} else if (t == 1) {
			small(ques[i][1], n, kth(ques[i][3]));
		} else if (t == 2) {
			number(ques[i][1], n, ques[i][2]);
		} else if (t == 4) {
			pre(ques[i][1], n, kth(ques[i][3]));
		} else {
			post(ques[i][1], n, kth(ques[i][3]));
		}
	}
	std::printf("3380(index+segment) pool: nodes=%d / MAXT=%d %s\n", cntt, MAXT, cntt > MAXT ? "OVERFLOW" : "ok");
	return 0;
}