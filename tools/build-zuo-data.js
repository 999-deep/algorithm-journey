#!/usr/bin/env node
/**
 * 从 md/classNNN.md + cpp/classNNN/ 重建左神题单数据。
 *
 * 用法：
 *   node tools/build-zuo-data.js --dry   # 只打印报告，不写文件
 *   node tools/build-zuo-data.js         # 写 jishi/zuo-data.json 与 jishi/zuo-data2.json
 *
 * 数据来源分两层：
 *   jishi/zuo-probs-curated.json —— 人工整理过的记录（字段最全，原样保留，不动）
 *   md + cpp                     —— 基线没覆盖到的集，每次运行都从源文件重新解析
 *
 * 因此本脚本可重复执行：新写完一集笔记、加了 cpp，再跑一次就会自动补进题单。
 */

const fs = require('fs');
const path = require('path');

const ROOT = path.resolve(__dirname, '..');
const MD_DIR = path.join(ROOT, 'md');
const CPP_DIR = path.join(ROOT, 'cpp');
const JISHI = path.join(ROOT, 'jishi');
const CURATED = path.join(JISHI, 'zuo-probs-curated.json');
const DRY = process.argv.includes('--dry');

const TOTAL_LESSONS = 212;
const TAGS = ['入门', '必备', '挺难'];
const CATS = ['排序', '位运算', '链表/栈/队列', '二叉树/递归', '并查集', '字符串', '动态规划',
  '树与高级结构', '数学', '双指针/二分', '前缀和/差分', '图论', '数据结构', '贪心', '基础/杂项'];

// md 标题里的【扩展】在旧数据里统一记作「必备」
const TAG_MAP = { '入门': '入门', '必备': '必备', '扩展': '必备', '挺难': '挺难' };

// 集号 -> 专题。只列人工基线里缺失的集，其余沿用基线。
const CAT_OVERRIDE = {
  110: '树与高级结构', 122: '树与高级结构', 123: '树与高级结构', 142: '数学',
  159: '树与高级结构', 160: '树与高级结构', 161: '树与高级结构', 162: '树与高级结构',
  163: '树与高级结构', 164: '图论', 165: '并查集',
  166: '树与高级结构', 167: '树与高级结构',
  168: '数据结构', 169: '数据结构', 170: '数据结构', 171: '数据结构',
  172: '数据结构', 173: '数据结构', 174: '数据结构', 175: '数据结构',
  176: '数据结构', 177: '数据结构', 178: '数据结构', 179: '数据结构',
  180: '树与高级结构', 181: '树与高级结构', 182: '树与高级结构',
  183: '树与高级结构', 184: '树与高级结构', 185: '树与高级结构', 186: '树与高级结构',
  192: '图论', 198: '图论', 199: '图论', 201: '树与高级结构'
};

const PLAT_RE = [
  { re: /luogu\.com\.cn\/problem\/([A-Z]+\d+)/i, name: '洛谷' },
  { re: /codeforces\.com\/problemset\/problem\/(\d+)\/([A-Z]\d?)/i, name: 'CF' },
  { re: /leetcode\.(?:cn|com)\/problems\/([a-z0-9-]+)/i, name: 'LeetCode' },
  { re: /ac\.wing\.com\/problem\/content\/(\d+)/i, name: 'AcWing' },
  { re: /nowcoder\.com\/(?:practice|exam)\/([a-z0-9-]+)/i, name: '牛客' },
  { re: /poj\.org\/problem\?id=(\d+)/i, name: 'POJ' }
];

const readUtf8 = p => fs.readFileSync(p, 'utf8').replace(/^\uFEFF/, '');
const lessonNo = n => String(n).padStart(3, '0');

function parseTitleLine(first) {
  const m = first.match(/^#\s*(\d+)\s*(?:【(.+?)】)?\s*(.*)$/);
  if (!m) return null;
  return { no: parseInt(m[1], 10), tagRaw: m[2] || '', name: (m[3] || '').trim() };
}

// 「## 一、Code01：最大异或和（P4735）」
function parseSectionHeadings(text) {
  const out = {};
  const re = /^##\s*[一二三四五六七八九十百]+、\s*(Code\d+|FollowUp\d*)\s*[：:]\s*(.+)$/gm;
  let m;
  while ((m = re.exec(text))) if (!out[m[1]]) out[m[1]] = m[2].trim();
  return out;
}

// 题目目录里的 - [Code01 最大异或和（P4735）](#p1)
function parseTocBullets(text) {
  const sec = text.split(/^##\s*题目目录\s*$/m)[1];
  if (!sec) return [];
  const body = sec.split(/^---\s*$/m)[0];
  const out = [];
  const re = /^-\s*\[([^\]]+)\]\(#(p\d+)\)/gm;
  let m;
  while ((m = re.exec(body))) out.push({ label: m[1].trim(), anchor: m[2] });
  return out;
}

// 正文/表格里 cpp 文件 -> 原题链接
function parseFileLinks(text) {
  const map = {};
  for (const line of text.split(/\r?\n/)) {
    if (line.indexOf('.cpp') < 0) continue;
    const urls = (line.match(/https?:\/\/[^\s)]+/g) || []).filter(u => PLAT_RE.some(p => p.re.test(u)));
    if (!urls.length) continue;
    for (const f of (line.match(/([A-Za-z0-9_]+\.cpp)/g) || [])) if (!map[f]) map[f] = urls[0];
  }
  return map;
}

function platOf(url) {
  for (const p of PLAT_RE) {
    const m = url.match(p.re);
    if (!m) continue;
    if (p.name === 'CF') return { plat: 'CF ' + m[1] + m[2], levelSrc: 'CF' };
    if (p.name === 'LeetCode') return { plat: 'LeetCode ' + m[1], levelSrc: '力扣' };
    return { plat: p.name + ' ' + m[1], levelSrc: p.name === '洛谷' ? '洛谷' : '估' };
  }
  return null;
}

// 标题里带题号时（表格没写链接的情况）反推标准题址
function inferFromTitle(title) {
  const p = title.match(/（(?:洛谷\s*)?P(\d+)）/);
  if (p) return { plat: '洛谷 P' + p[1], link: 'https://www.luogu.com.cn/problem/P' + p[1], levelSrc: '洛谷' };
  const cf = title.match(/（CF\s*(\d+)([A-Z]\d?)）/);
  if (cf) return { plat: 'CF ' + cf[1] + cf[2], link: 'https://codeforces.com/problemset/problem/' + cf[1] + '/' + cf[2], levelSrc: 'CF' };
  const poj = title.match(/（POJ\s*(\d+)）/);
  if (poj) return { plat: 'POJ ' + poj[1], link: 'http://poj.org/problem?id=' + poj[1], levelSrc: '估' };
  const lc = title.match(/（LeetCode\s*(\d+)）/);
  if (lc) return { plat: 'LeetCode ' + lc[1], link: '', levelSrc: '力扣' };
  return null;
}

const levelOf = tag => (tag === '挺难' ? '困难' : tag === '入门' ? '简单' : '中等');

// Code01_MaxXor1 -> Code01_MaxXor：同一题的多版本归一组
const groupKeyOf = file => {
  const base = file.replace(/\.cpp$/i, '');
  return base.replace(/(_?)(\d+)$/, '') || base;
};

function versionSuffix(total, file) {
  if (total <= 1) return '';
  const base = file.replace(/\.cpp$/i, '');
  const digit = (base.match(/(\d+)$/) || [])[1] || '';
  if (/java/i.test(base)) return '（Java 版' + (digit ? ' ' + digit : '') + '）';
  if (/_?cpp_?\d*$/i.test(base)) return '（C++ 版' + (digit ? ' ' + digit : '') + '）';
  if (digit === '1') return '（Java 直译版）';
  if (digit === '2') return '（C++ 稿还原版）';
  if (digit === '3') return '（第 3 版）';
  return '';
}

// 标题里的题号交给 plat 字段，标题只留题名
function cleanTitle(t) {
  return t
    .replace(/（(?:洛谷\s*)?(?:P\d+|LeetCode\s*\d+|CF\s*\d+[A-Z]\d?|POJ\s*\d+|AcWing\s*\d+)）\s*$/i, '')
    .replace(/^(?:P\d+|CF\s*\d+[A-Z]\d?|LeetCode\s*\d+|POJ\s*\d+)\s+/i, '')
    .trim();
}

function buildLesson(no) {
  const mdPath = path.join(MD_DIR, 'class' + lessonNo(no) + '.md');
  if (!fs.existsSync(mdPath)) return null;
  const text = readUtf8(mdPath);
  const head = parseTitleLine(text.split(/\r?\n/)[0]);
  if (!head) return null;

  const cppDir = path.join(CPP_DIR, 'class' + lessonNo(no));
  if (!fs.existsSync(cppDir)) return { head, problems: [] };
  const files = fs.readdirSync(cppDir)
    .filter(f => /\.cpp$/i.test(f) && !/^tests\.cpp$/i.test(f))
    .sort();
  if (!files.length) return { head, problems: [] };

  const headings = parseSectionHeadings(text);
  const toc = parseTocBullets(text);
  const links = parseFileLinks(text);
  const tocByCode = {};
  toc.forEach(t => {
    const m = t.label.match(/^(Code\d+|FollowUp\d*)\b[\s:：]*(.*)$/);
    if (m) tocByCode[m[1]] = m[2].trim();
  });

  const groups = {};
  for (const f of files) (groups[groupKeyOf(f)] = groups[groupKeyOf(f)] || []).push(f);

  const keys = Object.keys(groups).sort();
  const problems = [];

  keys.forEach((key, gi) => {
    const members = groups[key];
    const code = (key.match(/^(Code\d+|FollowUp\d*)/) || [])[1] || null;

    // 标题优先用带题号的目录项，其次用小节标题，最后按顺序对目录
    let raw = '';
    if (code && tocByCode[code] && /（(?:洛谷\s*)?(?:P\d+|CF\s*\d+|POJ\s*\d+|LeetCode\s*\d+)/.test(tocByCode[code])) raw = tocByCode[code];
    else if (code && headings[code]) raw = headings[code];
    else if (code && tocByCode[code]) raw = tocByCode[code];
    else if (toc[gi]) raw = toc[gi].label.replace(/^(Code\d+|FollowUp\d*)\s*/, '');
    if (!raw) raw = key;

    const url = members.map(f => links[f]).find(Boolean) || '';
    let plat = '课堂验证代码（无题号）';
    let link = url;
    let levelSrc = '估';
    const hit = url ? platOf(url) : null;
    if (hit) { plat = hit.plat; levelSrc = hit.levelSrc; }
    else {
      const inf = inferFromTitle(raw);
      if (inf) { plat = inf.plat; link = inf.link; levelSrc = inf.levelSrc; }
      else link = '';
    }

    const title = cleanTitle(raw) || key;
    const tag = TAG_MAP[head.tagRaw] || '必备';

    // LeetCode 的题址是 slug，平台名补回题号，便于一眼认出是哪题
    if (/^LeetCode /.test(plat)) {
      const n = raw.match(/LeetCode\s*(\d+)/);
      if (n) plat = 'LeetCode ' + n[1];
    }

    members.forEach(f => {
      problems.push({
        lesson: no,
        tag,
        cat: CAT_OVERRIDE[no] || '基础/杂项',
        code: f.replace(/\.cpp$/i, ''),
        title: title + versionSuffix(members.length, f),
        plat,
        link,
        search: '',
        md: '../md/class' + lessonNo(no) + '.md',
        lessonName: head.name,
        level: levelOf(tag),
        levelSrc: link ? levelSrc : (plat === '课堂验证代码（无题号）' ? '估' : levelSrc),
        desc: ''
      });
    });
  });

  return { head, problems };
}

function main() {
  const curated = JSON.parse(readUtf8(CURATED)).probs;
  const have = new Set(curated.map(p => p.lesson));

  const auto = [];
  const report = [];
  const empty = [];

  for (let no = 1; no <= TOTAL_LESSONS; no++) {
    const built = buildLesson(no);
    if (!built) continue;
    if (!built.problems.length) { empty.push(no); continue; }
    if (have.has(no)) continue;
    auto.push(...built.problems);
    report.push([no, built.head.name, built.problems.length]);
  }

  const merged = curated.concat(auto).sort((a, b) => a.lesson - b.lesson || a.code.localeCompare(b.code));
  const lessons = new Set(merged.map(p => p.lesson));

  console.log('人工基线:', curated.length, '条 /', have.size, '集');
  console.log('脚本补充:', auto.length, '条 /', report.length, '集');
  console.log('合计:', merged.length, '条 /', lessons.size, '集有题 /', TOTAL_LESSONS, '集课程');
  if (empty.length) console.log('无配套题（纯理论集）:', empty.join(','));

  if (DRY) {
    for (const [no, name, n] of report) console.log('  + ' + lessonNo(no) + '  ' + n + ' 条  ' + name);
    console.log('--- 样例 ---');
    auto.slice(0, 4).forEach(p => console.log(JSON.stringify(p)));
    return;
  }

  const cats = CATS.filter(c => merged.some(p => p.cat === c));
  const outA = {
    probs: merged.map(p => ({
      lesson: p.lesson, tag: p.tag, cat: p.cat, code: p.code, title: p.title,
      plat: p.plat, link: p.link, search: p.search, md: p.md, lessonName: p.lessonName
    })),
    cats, tags: TAGS, totalLessons: TOTAL_LESSONS
  };
  const outB = { probs: merged, cats, tags: TAGS, totalLessons: TOTAL_LESSONS };

  fs.writeFileSync(path.join(JISHI, 'zuo-data.json'), JSON.stringify(outA), 'utf8');
  fs.writeFileSync(path.join(JISHI, 'zuo-data2.json'), JSON.stringify(outB, null, 1), 'utf8');
  console.log('已写入 jishi/zuo-data.json 与 jishi/zuo-data2.json');
}

main();