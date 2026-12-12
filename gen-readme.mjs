// 全量重生成 cxx-notes/README.md（统计 + 目录表）
import fs from 'node:fs';
import path from 'node:path';

const ROOT = 'C:/Users/16581/Desktop/deeoseek/cxx-notes';
const MD = path.join(ROOT, 'md');
const CPP = path.join(ROOT, 'cpp');

const mds = fs.readdirSync(MD).filter((f) => /^class\d{3}\.md$/.test(f)).sort();
const rows = [];
let totalCpp = 0, totalLines = 0, tests = 0, javaTotal = 0;

for (const f of mds) {
  const no = f.slice(5, 8);
  const raw = fs.readFileSync(path.join(MD, f), 'utf8').replace(/^\uFEFF/, '');
  const first = raw.split('\n')[0];
  const m = first.match(/^#\s+\d{3}【([^】]+)】\s*(.*)$/);
  const tag = m ? m[1] : '';
  const title = m ? m[2].trim() : first.replace(/^#\s*/, '');
  const dir = path.join(CPP, 'class' + no);
  let cppCount = 0, lines = 0;
  if (fs.existsSync(dir)) {
    for (const c of fs.readdirSync(dir)) {
      if (!c.endsWith('.cpp')) continue;
      if (c === 'tests.cpp') { tests++; continue; }
      cppCount++;
      lines += fs.readFileSync(path.join(dir, c), 'utf8').split('\n').length;
    }
  }
  const jav = path.join('C:/Users/16581/Desktop/deeoseek/zuo-src/algorithm-journey-main/src/class' + no);
  const javaCount = fs.existsSync(jav) ? fs.readdirSync(jav).filter((x) => x.endsWith('.java')).length : 0;
  javaTotal += javaCount;
  totalCpp += cppCount; totalLines += lines;
  rows.push({ no, tag, title, cppCount, javaCount });
}

const L = [];
L.push(`# 《算法通关》1-${mds.length} 集 · C++17 转写`);
L.push('');
L.push(`左程云《算法通关》第 1–${mds.length} 集的 Java 源码逐类转写成 C++17，一个 .java 对应一个 .cpp，`);
L.push('类名、方法名、变量名、全部中文注释、题目链接、多版本实现一律保留。');
L.push('');
L.push('## 统计');
L.push('');
L.push('| 项 | 数量 |');
L.push('| --- | --- |');
L.push(`| 覆盖集数 | ${mds.length} |`);
L.push(`| 原始 java 文件 | ${javaTotal} |`);
L.push(`| 转写 cpp 实现文件 | ${totalCpp} |`);
L.push(`| 实现代码行数 | ${totalLines.toLocaleString()} |`);
L.push(`| 每集对拍测试 | ${tests} 个 tests.cpp |`);
L.push(`| 笔记 | ${mds.length} 篇 |`);
L.push('');
L.push('> 008、029、088 三集在原仓库里没有代码，只有课件，按课件写了理论笔记。');
L.push('');
L.push('## 目录');
L.push('');
L.push('| 集 | 标题 | C++ 文件 | 笔记 |');
L.push('| --- | --- | --- | --- |');
for (const r of rows) {
  const h = `[class${r.no}.md](md/class${r.no}.md)`;
  L.push(`| ${r.no} | ${r.tag ? '【' + r.tag + '】' : ''}${r.title} | ${r.cppCount || '—'} | ${h} |`);
}
fs.writeFileSync(path.join(ROOT, 'README.md'), L.join('\n') + '\n', 'utf8');
console.log('readme rows:', rows.length, 'cpp:', totalCpp, 'lines:', totalLines, 'tests:', tests);