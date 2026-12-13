// ============================================================
// 第 014 集【入门】队列和栈入门题目-栈和队列相互实现  ·  ConvertQueueAndStack
// 题目：用栈实现队列 + 用队列实现栈（两个 LeetCode 设计题，与原 Java 一样放在同一个文件里）
//   MyQueue：只允许用两个栈 in / out，实现队列的 push / pop / peek / empty
//   MyStack：只允许用一个队列，实现栈的 push / pop / top / empty
// 题目链接：https://leetcode.cn/problems/implement-queue-using-stacks/
//           https://leetcode.cn/problems/implement-stack-using-queues/
// 原文件  ：src/class014/ConvertQueueAndStack.java
// 编译    ：g++ -std=c++17 -O2 -Wall ConvertQueueAndStack.cpp -o ConvertQueueAndStack
// 说明    ：这是 LeetCode 设计题，原 Java 没有 main。
//           本题 LeetCode 要求的类名就是 MyQueue / MyStack（不是 Solution），
//           提交时把下面同名的内层 struct 提到顶层、去掉外层 ConvertQueueAndStack 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct ConvertQueueAndStack {

	// 测试链接 : https://leetcode.cn/problems/implement-queue-using-stacks/
	struct MyQueue {

		stack<int> in;

		stack<int> out;

		MyQueue() {
			// C++ 的 stack 默认构造即空栈，等价于 Java 里的 new Stack<Integer>()
		}

		// 倒数据
		// 从in栈，把数据倒入out栈
		// 1) out空了，才能倒数据
		// 2) 如果倒数据，in必须倒完
	private:
		void inToOut() {
			if (out.empty()) {
				while (!in.empty()) {
					out.push(in.top());
					in.pop();
				}
			}
		}

	public:
		void push(int x) {
			in.push(x);
			inToOut();
		}

		int pop() {
			inToOut();
			int x = out.top();
			out.pop();
			return x;
		}

		int peek() {
			inToOut();
			return out.top();
		}

		bool empty() {
			return in.empty() && out.empty();
		}

	};

	// 测试链接 : https://leetcode.cn/problems/implement-stack-using-queues/
	struct MyStack {

		queue<int> que;

		MyStack() {
			// C++ 的 queue 默认构造即空队列，等价于 Java 里的 new LinkedList<Integer>()
		}

		// O(n)
		void push(int x) {
			int n = (int) que.size();
			que.push(x);
			for (int i = 0; i < n; i++) {
				que.push(que.front());
				que.pop();
			}
		}

		int pop() {
			int x = que.front();
			que.pop();
			return x;
		}

		int top() {
			return que.front();
		}

		bool empty() {
			return que.empty();
		}

	};

};

// 原 Java 没有 main（LeetCode 设计题），这里给一个最小自测入口，方便单独运行本文件。
// 真正的对拍/边界测试在 tests.cpp 里（用 #define NO_MAIN 后 include 本文件）。
#ifndef NO_MAIN
int main() {
	ConvertQueueAndStack::MyQueue q;
	q.push(1);
	q.push(2);
	cout << q.peek() << " " << q.pop() << " " << q.empty() << "\n"; // 1 1 0

	ConvertQueueAndStack::MyStack s;
	s.push(1);
	s.push(2);
	cout << s.top() << " " << s.pop() << " " << s.empty() << "\n"; // 2 2 0
	return 0;
}
#endif