#!/usr/bin/env node
/**
 * 路线页（index.html）的自检与计数自纠正。
 *
 * 路线页是站里唯一手写的课程结构：212 集、67 个专题、1154 条例题。手写就会有
 * 计数过期的问题（比如某集加了两道题，「3 道例题」还写着 3）。这个脚本负责：
 *
 *   1. 校验每集、每专题、每阶段的题数文案是否与实际 li 行数一致
 *   2. 校验每条例题的 C++ 链接指向的文件真的存在
 *   3. 列出 cpp/ 里有、路线页却没有挂成例题的文件（可能是漏挂，也可能只是辅助文件）
 *
 * 用法：
 *   node tools/sync-route.js           # 只检查，有问题时非零退出
 *   node tools/sync-route.js --fix     # 把计数文案改成实际值（不动题目行本身）
 *
 * 有意不做的事：不自动生成/覆盖题目行。1154 条题名和讲解锚点是人工校对过
 * 的内容（比如「异或（路径 / 子树）」这种题名和 md 标题并不相同），机器重写
 * 只会把它们冲掉；所以这里只补计数、只报告缺口，由人决定要不要挂。
 */

const fs = require('fs');
const path = require('path');

const ROOT = path.resolve(__dirname, '..');
const PAGE = path.join(ROOT, 'index.html');
const FIX = process.argv.includes('--fix');
const pad = n => String(n).padStart(3, '0');
const groupKey = c => c.replace(/(_?)(\d+)$/, '') || c;

const html = fs.readFileSync(PAGE, 'utf8').replace(/^\uFEFF/, '');

// ---------- 扫描结构 ----------
const stages = [];
const stageStarts = [...html.matchAll(/<details class="st" id="s\d+">/g)].map(m => m.index);
for (let i = 0; i < stageStarts.length; i++) {
  const start = stageStarts[i];
  const end = i + 1 < stageStarts.length ? stageStarts[i + 1] : html.length;
  const seg = html.slice(start, end);
  const stage = {
    start, end,
    label: (seg.match(/<span class="sr">([^<]*)<\/span>/) || [])[1] || '',
    labelPos: seg.indexOf('<span class="sr">'),
    topics: []
  };

  const topicStarts = [...seg.matchAll(/<details class="tp" id="[^"]+">/g)].map(m => m.index);
  for (let j = 0; j < topicStarts.length; j++) {
    const tStart = topicStarts[j];
    const tEnd = j + 1 < topicStarts.length ? topicStarts[j + 1] : seg.length;
    const tseg = seg.slice(tStart, tEnd);
    const topic = {
      start: start + tStart, end: start + tEnd,
      name: (tseg.match(/<span class="tn">([^<]*)<\/span>/) || [])[1] || '',
      label: (tseg.match(/<span class="tr">([^<]*)<\/span>/) || [])[1] || '',
      labelPos: tseg.indexOf('<span class="tr">'),
      lessons: []
    };

    const lesRe = /<details class="les" id="l(\d{3})"[^>]*>/g;
    const lesStarts = [...tseg.matchAll(lesRe)].map(m => m.index);
    for (let k = 0; k < lesStarts.length; k++) {
      const lStart = lesStarts[k];
      const lEnd = k + 1 < lesStarts.length ? lesStarts[k + 1] : tseg.length;
      const lseg = tseg.slice(lStart, lEnd);
      const rows = [...lseg.matchAll(/<li id="exercise-\d+-([^"]+)">/g)].map(m => ({
        code: m[1],
        cpp: [...lseg.slice(m.index).matchAll(/source\.html\?file=cpp\/[^"]+?\/([^"\/]+\.cpp)/g)]
          .map(x => x[1])
      }));
      const no = parseInt((lseg.match(/<span class="ln2">(\d{3})<\/span>/) || [])[1], 10);
      topic.lessons.push({
        start: start + tStart + lStart,
        end: start + tStart + lEnd,
        no,
        rows: rows.length,
        codes: rows.map(r => r.code),
        files: rows.flatMap(r => r.cpp),
        label: (lseg.match(/<span class="pc">([^<]*)<\/span>/) || [])[1] || '',
        labelPos: lseg.indexOf('<span class="pc">')
      });
    }
    stage.topics.push(topic);
  }
  stages.push(stage);
}

// ---------- 校验 ----------
const problems = [];
const notes = [];
const repl = [];

// 文案里除了「N 集 · M 道例题」还可能有「· 3 道真题」这类尾巴，只替换对应数字，尾巴原样保留
function patchLabel(label, fixes) {
  const parts = label.split(' · ');
  const out = parts.slice();
  for (const [re, value] of fixes) {
    const i = out.findIndex(p => re.test(p));
    if (i < 0) return null;
    out[i] = value;
  }
  return out.join(' · ');
}

for (const st of stages) {
  const topicCount = st.topics.length;
  const lessonCount = st.topics.reduce((a, t) => a + t.lessons.length, 0);
  const expect = patchLabel(st.label, [[/^\d+\s*个专题$/, `${topicCount} 个专题`], [/^\d+\s*集$/, `${lessonCount} 集`]]);
  if (!expect) {
    notes.push(`阶段「${st.label}」文案格式不认识，跳过`);
  } else if (st.label !== expect) {
    problems.push(`阶段「${st.label}」应为「${expect}」`);
    if (st.labelPos >= 0) repl.push({ start: st.start + st.labelPos, end: st.start + st.labelPos + ('<span class="sr">' + st.label + '</span>').length, text: `<span class="sr">${expect}</span>` });
  }

  for (const tp of st.topics) {
    const lessons = tp.lessons;
    const rows = lessons.reduce((a, l) => a + l.rows, 0);
    const expect = patchLabel(tp.label, [[/^\d+\s*集$/, `${lessons.length} 集`], [/^\d+\s*道例题$/, `${rows} 道例题`]]);
    if (!expect) {
      notes.push(`专题「${tp.name}」文案格式不认识，跳过`);
    } else if (tp.label !== expect) {
      problems.push(`专题「${tp.name}」应为「${expect}」，实为「${tp.label}」`);
      if (tp.labelPos >= 0) repl.push({ start: tp.start + tp.labelPos, end: tp.start + tp.labelPos + ('<span class="tr">' + tp.label + '</span>').length, text: `<span class="tr">${expect}</span>` });
    }

    for (const les of lessons) {
      if (les.rows > 0) {
        const expect = patchLabel(les.label, [[/^\d+\s*道例题$/, `${les.rows} 道例题`]]);
        if (expect && les.label !== expect) {
          problems.push(`第 ${pad(les.no)} 集应为「${expect}」，实为「${les.label}」`);
          if (les.labelPos >= 0) repl.push({ start: les.start + les.labelPos, end: les.start + les.labelPos + ('<span class="pc">' + les.label + '</span>').length, text: `<span class="pc">${expect}</span>` });
        }
      } else if (les.labelPos >= 0) {
        problems.push(`第 ${pad(les.no)} 集没有例题，却还挂着「${les.label}」`);
      }
      for (const f of les.files) {
        const p = path.join(ROOT, 'cpp', 'class' + pad(les.no), f);
        if (!fs.existsSync(p)) problems.push(`第 ${pad(les.no)} 集链接的 ${f} 不存在`);
      }
    }
  }
}

// cpp 里有、路线页没挂的。区分两种：
//   真的漏了一题 —— md 里这道题有独立小节（## 五、Code04：xxx），却不在路线页
//   辅助文件 —— 造数据/节点池探针/同题另解/Java 副本，本来就不该挂成例题
const gaps = [];
for (let no = 1; no <= 212; no++) {
  const dir = path.join(ROOT, 'cpp', 'class' + pad(no));
  if (!fs.existsSync(dir)) continue;
  const files = new Set(fs.readdirSync(dir).filter(f => /\.cpp$/i.test(f) && !/^tests\.cpp$/i.test(f)).map(f => groupKey(f.replace(/\.cpp$/i, ''))));
  const hung = new Set();
  for (const st of stages) for (const tp of st.topics) for (const les of tp.lessons) if (les.no === no) les.codes.forEach(c => hung.add(groupKey(c)));
  const left = [...files].filter(f => !hung.has(f));
  if (!left.length) continue;

  const mdPath = path.join(ROOT, 'md', 'class' + pad(no) + '.md');
  const md = fs.existsSync(mdPath) ? fs.readFileSync(mdPath, 'utf8') : '';
  for (const f of left) {
    const code = (f.match(/^code\d+/i) || [])[0];
    const isCopy = /java/i.test(f);
    // md 里有没有这道题的独立小节标题
    const hasSection = code ? new RegExp('^#{2,4}[^\\n]*\\b' + code + '\\s*[:：]', 'mi').test(md) : false;
    if (hasSection && !isCopy) {
      gaps.push(`第 ${pad(no)} 集 ${f}：md 里有独立小节，路线页没挂成例题`);
    }
  }
}

// ---------- 输出 ----------
const totalRows = stages.reduce((a, s) => a + s.topics.reduce((b, t) => b + t.lessons.reduce((c, l) => c + l.rows, 0), 0), 0);
const totalTopics = stages.reduce((a, s) => a + s.topics.length, 0);
console.log(`路线页：${stages.length} 阶段 / ${totalTopics} 专题 / ${totalRows} 道例题`);

if (problems.length) {
  console.log(`\n计数不一致 ${problems.length} 处：`);
  problems.slice(0, 20).forEach(p => console.log('  ' + p));
  if (problems.length > 20) console.log(`  ……还有 ${problems.length - 20} 处`);
}
if (notes.length) {
  console.log(`\n需要人工看 ${notes.length} 条：`);
  notes.slice(0, 15).forEach(p => console.log('  ' + p));
  if (notes.length > 15) console.log(`  ……还有 ${notes.length - 15} 条`);
}
if (gaps.length) {
  console.log(`\n疑似漏挂 ${gaps.length} 条：`);
  gaps.forEach(p => console.log('  ' + p));
}

if (FIX && repl.length) {
  repl.sort((a, b) => b.start - a.start);
  let out = html;
  for (const r of repl) out = out.slice(0, r.start) + r.text + out.slice(r.end);
  fs.writeFileSync(PAGE, out, 'utf8');
  console.log(`\n已修正 ${repl.length} 处计数文案`);
}

if (!FIX && problems.length) process.exitCode = 1;