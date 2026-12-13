// ============================================================
// 第 014 集【入门】队列和栈入门题目-栈和队列相互实现  ·  tests.cpp
// 测试方式：
//   1) 小数据随机对拍：MyQueue 对 std::queue、MyStack 对 std::stack，逐操作比对结果
//   2) 最大数据边界：10 万次 push 后再全部 pop/peek，检查顺序完全一致
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "ConvertQueueAndStack.cpp"

#include <random>

using namespace std;

static int failures = 0;

static void check(bool ok, const string &what, int step) {
	if (!ok) {
		failures++;
		cout << "FAIL: " << what << "  at step " << step << "\n";
	}
}

// ---------- 1. 小数据随机对拍 ----------
static void randomCrossCheck(int rounds, int steps, unsigned seed) {
	mt19937 rng(seed);
	uniform_int_distribution<int> opDist(0, 3);
	uniform_int_distribution<int> valDist(-1000, 1000);

	for (int r = 0; r < rounds; r++) {
		ConvertQueueAndStack::MyQueue mq;
		queue<int> refQ;

		for (int step = 0; step < steps; step++) {
			int op = opDist(rng);
			if (refQ.empty()) {
				op = 0; // 空的时候只能 push，避免非法操作
			}
			if (op == 0) {
				int x = valDist(rng);
				mq.push(x);
				refQ.push(x);
				check(mq.empty() == refQ.empty(), "MyQueue empty after push", step);
			} else if (op == 1) {
				int a = mq.pop();
				int b = refQ.front();
				refQ.pop();
				check(a == b, "MyQueue pop value", step);
			} else if (op == 2) {
				check(mq.peek() == refQ.front(), "MyQueue peek value", step);
			} else {
				check(mq.empty() == refQ.empty(), "MyQueue empty state", step);
			}
		}
		// 收尾：把剩下的全部弹空，顺序必须一致
		while (!refQ.empty()) {
			int a = mq.pop();
			int b = refQ.front();
			refQ.pop();
			check(a == b, "MyQueue drain order", -1);
		}
		check(mq.empty(), "MyQueue empty after drain", -1);
	}
}

static void randomCrossCheckStack(int rounds, int steps, unsigned seed) {
	mt19937 rng(seed);
	uniform_int_distribution<int> opDist(0, 3);
	uniform_int_distribution<int> valDist(-1000, 1000);

	for (int r = 0; r < rounds; r++) {
		ConvertQueueAndStack::MyStack ms;
		stack<int> refS;

		for (int step = 0; step < steps; step++) {
			int op = opDist(rng);
			if (refS.empty()) {
				op = 0;
			}
			if (op == 0) {
				int x = valDist(rng);
				ms.push(x);
				refS.push(x);
				check(ms.empty() == refS.empty(), "MyStack empty after push", step);
			} else if (op == 1) {
				int a = ms.pop();
				int b = refS.top();
				refS.pop();
				check(a == b, "MyStack pop value", step);
			} else if (op == 2) {
				check(ms.top() == refS.top(), "MyStack top value", step);
			} else {
				check(ms.empty() == refS.empty(), "MyStack empty state", step);
			}
		}
		while (!refS.empty()) {
			int a = ms.pop();
			int b = refS.top();
			refS.pop();
			check(a == b, "MyStack drain order", -1);
		}
		check(ms.empty(), "MyStack empty after drain", -1);
	}
}

// ---------- 2. 最大数据边界 ----------
static void bigBoundary(int n) {
	ConvertQueueAndStack::MyQueue mq;
	for (int i = 0; i < n; i++) {
		mq.push(i);
	}
	for (int i = 0; i < n; i++) {
		check(mq.peek() == i, "big MyQueue peek", i);
		check(mq.pop() == i, "big MyQueue pop", i);
	}
	check(mq.empty(), "big MyQueue empty at end", -1);

	ConvertQueueAndStack::MyStack ms;
	for (int i = 0; i < n; i++) {
		ms.push(i);
	}
	for (int i = n - 1; i >= 0; i--) {
		check(ms.top() == i, "big MyStack top", i);
		check(ms.pop() == i, "big MyStack pop", i);
	}
	check(ms.empty(), "big MyStack empty at end", -1);
}

// ---------- 3. 互逆验证：MyQueue 弹完再装回 MyStack，出栈顺序应等于入队顺序 ----------
static void crossStructure(int n) {
	ConvertQueueAndStack::MyQueue mq;
	ConvertQueueAndStack::MyStack ms;
	for (int i = 0; i < n; i++) {
		mq.push(i);
	}
	for (int i = 0; i < n; i++) {
		ms.push(mq.pop()); // 队列顺序压栈 -> 出栈即反序
	}
	for (int i = n - 1; i >= 0; i--) {
		check(ms.pop() == i, "cross structure order", i);
	}
}

int main() {
	randomCrossCheck(200, 60, 20261211u);
	randomCrossCheckStack(200, 60, 20261212u);
	crossStructure(1000);
	bigBoundary(100000);

	if (failures == 0) {
		cout << "all pass\n";
	} else {
		cout << failures << " checks failed\n";
	}
	return failures == 0 ? 0 : 1;
}