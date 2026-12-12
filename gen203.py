# -*- coding: utf-8 -*-
"""把 class203 的 java 版本机械转成 C++17（保留原注释与命名），main 手写。"""
import re, os, io

SRC = r'C:/Users/16581/Desktop/deeoseek/zuo-src/algorithm-journey-main/src/class203'
DST = r'C:/Users/16581/Desktop/deeoseek/cxx-notes/cpp/class203'

HEAD = """// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  {name}
// 题目：{title}
//   {desc1}
//   {desc2}
// 题目链接：{link}
// 原文件  ：src/class203/{name}.java
// 编译    ：g++ -std=c++17 -O2 -Wall {name}.cpp -o {name}
// 说明    ：{note}
// ============================================================
"""

NOTE_JAVA = "由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。"
NOTE_CPP = "原 java 文件里就是注释掉的 C++ 版，这里原样还原为可编译的 cpp，逻辑与 java 版一致。"

def head(name, title, desc1, desc2, link, note=NOTE_JAVA):
    return HEAD.format(name=name, title=title, desc1=desc1, desc2=desc2, link=link, note=note)

MAINS = {}

MAINS['Code01_WaterManager1'] = r'''
#ifndef NO_MAIN
int main() {
    // 原 java 用自定义 FastReader，这里用关同步的 cin（读入量 3*10^5 级别，够快）
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_WaterManager1;
    cin >> C::n >> C::m >> C::q;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    for (int i = 1; i <= C::q; i++) {
        cin >> C::qop[i] >> C::qx[i] >> C::qy[i];
    }
    C::prepare();
    for (int i = C::q; i >= 1; i--) {
        if (C::qop[i] == 1) {
            C::split(C::qx[i], C::qy[i]);
            C::ans[i] = C::ew[C::maxEdge[C::qy[i]]];
        } else {
            C::addEdge(C::edgeMap[C::key(C::qx[i], C::qy[i])]);
        }
    }
    for (int i = 1; i <= C::q; i++) {
        if (C::qop[i] == 1) {
            cout << C::ans[i] << '\n';
        }
    }
    return 0;
}
#endif
'''

MAINS['Code02_MinimumDifference1'] = r'''
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_MinimumDifference1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
'''

MAINS['Code03_MagicForest1'] = r'''
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_MagicForest1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ea[i] >> C::eb[i];
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
'''

MAINS['Code04_Warmth1'] = r'''
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Warmth1;
    cin >> C::n >> C::m;
    C::et[0] = C::INF;
    string op;
    int e, x, y, t, l;
    for (int i = 1; i <= C::m; i++) {
        cin >> op;
        if (op == "find") {
            cin >> e >> x >> y >> t >> l;
            e++;
            x++;
            y++;
            C::ex[e] = x;
            C::ey[e] = y;
            C::et[e] = t;
            C::el[e] = l;
            C::addEdge(e);
        } else if (op == "move") {
            cin >> x >> y;
            x++;
            y++;
            cout << C::query(x, y) << '\n';
        } else {
            cin >> e >> l;
            e++;
            C::change(e, l);
        }
    }
    return 0;
}
#endif
'''

MAINS['Code05_StrictSecondMinimum1'] = r'''
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_StrictSecondMinimum1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    for (int i = 0; i <= C::n; i++) {
        C::max1[i] = C::max2[i] = -C::INF;
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
'''

MAINS['Code05_StrictSecondMinimum3'] = r'''
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_StrictSecondMinimum3;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    for (int i = 1; i <= C::n; i++) {
        C::father[i] = i;
    }
    for (int i = 0; i <= C::n; i++) {
        C::max1[i] = C::max2[i] = -C::INF;
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
'''

MAINS['Code06_ChangingRoads1'] = r'''
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_ChangingRoads1;
    cin >> C::n;
    int day = C::MAXD - 1;
    for (int i = 1; i < C::n; i++) {
        cin >> C::ex[++C::cnte];
        cin >> C::ey[C::cnte];
        cin >> C::ew[C::cnte];
        C::add(1, day, C::cnte, 1, day, 1);
    }
    cin >> C::m;
    for (int i = 1, l, r; i <= C::m; i++) {
        cin >> C::ex[++C::cnte];
        cin >> C::ey[C::cnte];
        cin >> C::ew[C::cnte];
        cin >> l;
        cin >> r;
        C::add(l, r, C::cnte, 1, day, 1);
    }
    C::dfs(1, day, 1);
    for (int i = 1; i <= day; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
'''

MAINS['Code07_CityConstruction1'] = r'''
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_CityConstruction1;
    cin >> C::n >> C::m >> C::q;
    C::cnte = C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    for (int i = 1; i <= C::q; i++) {
        int e, w;
        cin >> e >> w;
        C::changeEdge[i] = e;
        C::ex[++C::cnte] = C::ex[e];
        C::ey[C::cnte] = C::ey[e];
        C::ew[C::cnte] = w;
    }
    C::prepare();
    C::dfs(1, C::q, 1);
    for (int i = 1; i <= C::q; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
'''

META = {
 'Code01_WaterManager1': ('水管局长（洛谷 P4172）',
    'n 个点 m 条无向边，q 次操作：1 x y 查询 x→y 所有路径中「最大边权的最小值」，',
    '2 x y 删除 x、y 之间的直接边；任意时刻图连通、无重边无自环。',
    'https://www.luogu.com.cn/problem/P4172'),
 'Code02_MinimumDifference1': ('最小差值生成树（洛谷 P4234）',
    'n 个点 m 条无向边，选一棵生成树，让「树中最大边权 - 最小边权」最小，输出该差值。',
    '图保证连通，可能有自环。',
    'https://www.luogu.com.cn/problem/P4234'),
 'Code03_MagicForest1': ('魔法森林（洛谷 P2387）',
    '每条边有两种权 a、b，路径代价 = 路径上最大 a + 路径上最大 b，',
    '求 1 号点到 n 号点的最小代价，不可达输出 -1。',
    'https://www.luogu.com.cn/problem/P2387'),
 'Code04_Warmth1': ('温暖会指引我们前行（洛谷 P6664 / UOJ 274）',
    '道路有温度和长度两种权值，温度互不相同；x→y 的「最佳路径」是把路径上的道路按温度',
    '升序排成序列后字典序最大的那条。操作：find 加边、move 查最佳路径长度和、change 改长度。',
    'https://www.luogu.com.cn/problem/P6664'),
 'Code05_StrictSecondMinimum1': ('严格次小生成树（洛谷 P4180，LCT 判连通）',
    '求边权和严格大于最小生成树的「次小生成树」边权和，保证存在。',
    '本版用 LCT 的 findroot 判连通，java 会被卡常，只作思路对照。',
    'https://www.luogu.com.cn/problem/P4180'),
 'Code05_StrictSecondMinimum3': ('严格次小生成树（洛谷 P4180，并查集判连通）',
    '同上，但连通性交给并查集判断，少一半 LCT 操作，java 也能过。',
    '这是本题的正式解法。',
    'https://www.luogu.com.cn/problem/P4180'),
 'Code06_ChangingRoads1': ('变化的道路（洛谷 P4319）',
    'n 个点先有一棵始终存在的树；另有 m 条只在 [l, r] 天存在的道路，边权是过路费（同一天只收一次）。',
    '求每天从 1 号点出发遍历所有点的最小总费用 + 1，天数固定 32766。',
    'https://www.luogu.com.cn/problem/P4319'),
 'Code07_CityConstruction1': ('城市建设（洛谷 P3206）',
    'n 个点 m 条无向边，q 次把第 e 条边的边权改成 w，每次修改后输出当前最小生成树边权和。',
    '边权 0..5*10^7，m、q <= 5*10^4。',
    'https://www.luogu.com.cn/problem/P3206'),
}

def indent(s):
    sp = len(s) - len(s.lstrip(' '))
    return ' ' * (sp - sp % 4)

def fix_maps(st):
    while 'edgeMap.get(' in st:
        i = st.index('edgeMap.get(')
        j = i + len('edgeMap.get(')
        depth, k = 1, j
        while k < len(st) and depth:
            if st[k] == '(':
                depth += 1
            elif st[k] == ')':
                depth -= 1
            k += 1
        st = st[:i] + 'edgeMap[' + st[j:k - 1] + ']' + st[k:]
    while 'edgeMap.put(' in st:
        i = st.index('edgeMap.put(')
        j = i + len('edgeMap.put(')
        depth, k, comma = 1, j, -1
        while k < len(st) and depth:
            c = st[k]
            if c == '(':
                depth += 1
            elif c == ')':
                depth -= 1
            elif c == ',' and depth == 1:
                comma = k
            k += 1
        a, b = st[j:comma].strip(), st[comma + 1:k - 1].strip()
        st = st[:i] + 'edgeMap[' + a + '] = ' + b + st[k:]
    return st

def convert_cppfile(name):
    """_2/_4 文件整份是注释掉的 C++，去掉 // 后从 #include 开始整段导出。"""
    path = os.path.join(SRC, name + '.java')
    text = io.open(path, encoding='utf-8').read().replace('\r\n', '\n')
    lines = []
    for ln in text.split('\n'):
        t = ln.strip()
        if t.startswith('//'):
            lines.append(t[2:] if t == '//' else (t[3:] if t[2] == ' ' else t[2:]))
        else:
            lines.append(ln)
    start = 0
    for i, ln in enumerate(lines):
        if ln.strip().startswith('#include'):
            start = i
            break
    body = lines[start:]
    while body and body[0].strip() == '':
        body.pop(0)
    while body and body[-1].strip() == '':
        body.pop()
    meta = META.get(name) or META.get(name[:-1] + '1') or META.get(name[:-1] + '3')
    title, d1, d2, link = meta
    return head(name, title, d1, d2, link) + '\n'.join(body) + '\n'

def convert(name):
    path = os.path.join(SRC, name + '.java')
    text = io.open(path, encoding='utf-8').read().replace('\r\n', '\n')
    lines = text.split('\n')
    # 截到 main 之前
    cut = len(lines)
    for i, ln in enumerate(lines):
        if 'public static void main' in ln:
            cut = i
            break
    body = lines[:cut]
    out = []
    for ln in body:
        s = ln.replace('\t', '    ')
        st = s.strip()
        if st.startswith('package ') or st.startswith('import '):
            continue
        if re.match(r'^public class \w+ \{$', st):
            cls = st.split()[2].rstrip('{').strip()
            out.append('// 保留原 Java 类名')
            out.append('struct ' + cls + ' {')
            continue
        # 常量
        st = re.sub(r'^public static int (\w+) = ', r'static const int \1 = ', st)
        # 数组 / 容器
        m = re.match(r'^public static (int|boolean|long)\[\] (\w+) = new \1\[(.+)\];$', st)
        if m:
            t = {'int': 'int', 'boolean': 'bool', 'long': 'long long'}[m.group(1)]
            out.append('    inline static %s %s[%s];' % (t, m.group(2), m.group(3)))
            continue
        if st.startswith('public static HashMap<Long, Integer> edgeMap = new HashMap<>();'):
            out.append('    inline static unordered_map<long long, int> edgeMap;')
            continue
        # 标量（可能多个声明符）
        m = re.match(r'^public static (int|long) ([\w, ]+?)( = .+)?;$', st)
        if m:
            t = {'int': 'int', 'long': 'long long'}[m.group(1)]
            init = m.group(3) or ''
            out.append('    inline static %s %s%s;' % (t, m.group(2), init))
            continue
        # 方法
        m = re.match(r'^public static (void|int|long|boolean) (\w+\()', st)
        if m:
            t = {'void': 'void', 'int': 'int', 'long': 'long long', 'boolean': 'bool'}[m.group(1)]
            st = re.sub(r'^public static (void|int|long|boolean) ', 'static %s ' % t, st)
            out.append(indent(s) + st)
            continue
        # 局部类型
        st = re.sub(r'\bboolean\b', 'bool', st)
        st = re.sub(r'\bMath\.min\(', 'min(', st)
        st = re.sub(r'\bMath\.max\(', 'max(', st)
        st = st.replace('Integer.MAX_VALUE', 'INT_MAX')
        st = st.replace('(long) ', '(long long) ')
        st = re.sub(r'(?<![\w.])long (\w+) =', r'long long \1 =', st)
        st = fix_maps(st)
        out.append(indent(s) + st)

    # 去掉尾部的空行
    while out and out[-1].strip() == '':
        out.pop()
    code = '\n'.join(out) + '\n\n};\n' + MAINS[name]
    title, d1, d2, link = META[name]
    return head(name, title, d1, d2, link) + '#include <bits/stdc++.h>\nusing namespace std;\n\n' + code

ALL = sorted(x[:-5] for x in os.listdir(SRC) if x.endswith('.java'))
for name in ALL:
    txt = convert(name) if name in MAINS else convert_cppfile(name)
    with io.open(os.path.join(DST, name + '.cpp'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(txt)
    print('wrote', name)



