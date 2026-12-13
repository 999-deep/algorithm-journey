// 节点池实测：P4175（Code07_NetworkManagement1.cpp）
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-function -o pool4175.exe pool4175.cpp

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include <vector>

#define NO_MAIN
#include "Code07_NetworkManagement1.cpp"
#undef NO_MAIN

static uint64_t st = 0x452821E638D01377ULL;

static int ri(int lo, int hi) {
	st ^= st << 7;
	st ^= st >> 9;
	return lo + (int) (st % (uint64_t) (hi - lo + 1));
}

int main() {
	n = 80000;
	m = 80000;
	cntg = 0;
	for (int i = 1; i <= n; i++) {
		head[i] = 0;
		arr[i] = ri(0, 100000000);
	}
	std::vector<int> perm(n + 1);
	for (int i = 1; i <= n; i++) {
		perm[i] = i;
	}
	for (int i = n; i >= 2; i--) {
		std::swap(perm[i], perm[ri(1, i)]);
	}
	for (int i = 2; i <= n; i++) {
		int p = perm[ri(1, i - 1)];
		addEdge(p, perm[i]);
		addEdge(perm[i], p);
	}
	for (int i = 1; i <= m; i++) {
		ques[i][0] = (ri(0, 1) == 0) ? 0 : ri(1, 4);
		ques[i][1] = ri(1, n);
		ques[i][2] = (ques[i][0] == 0) ? ri(0, 100000000) : ri(1, n);
	}
	std::printf("4175 setup...\n");
	std::fflush(stdout);
	prepare();
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 0) {
			update(ques[i][1], ques[i][2]);
		} else {
			query(ques[i][1], ques[i][2], ques[i][0]);
		}
	}
	std::printf("4175 pool: nodes=%d / MAXT=%d %s\n", cntt, MAXT, cntt > MAXT ? "OVERFLOW" : "ok");
	return 0;
}