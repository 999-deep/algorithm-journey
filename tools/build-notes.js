// 把 md/classNNN.md 渲染成 notes/classNNN.html。
const fs = require('fs');
const { execFileSync } = require('node:child_process');
const P = require('path');
const katex = require('katex');
process.chdir(P.resolve(__dirname, '..'));
const KS = [];

function esc(s) { return s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;'); }

function inline(s) {
  s = s.replace(/\$\$([^$]+?)\$\$/g, (m, tex) => { KS.push(katex.renderToString(tex.trim(), { displayMode: true, throwOnError: false, output: 'html' })); return '\u0003' + (KS.length - 1) + '\u0004'; });
  s = s.replace(/\$([^$\n]+?)\$/g, (m, tex) => { KS.push(katex.renderToString(tex.trim(), { displayMode: false, throwOnError: false, output: 'html' })); return '\u0003' + (KS.length - 1) + '\u0004'; });
  s = s.replace(/`([^`]+)`/g, (m, c) => '\u0001' + esc(c) + '\u0002');
  s = s.replace(/\*\*([^*]+)\*\*/g, '<strong>$1</strong>');
  s = s.replace(/\[([^\]]+)\]\(([^)]+)\)/g, (m, t, u) => '<a href="' + u + '">' + t + '</a>');
  s = s.replace(/&lt;(https?:\/\/[^&]+)&gt;/g, (m, u) => '<a href="' + u + '">' + u + '</a>');
  s = s.replace(/\u0001([^\u0002]*)\u0002/g, (m, c) => '<code>' + c + '</code>');
  return s;
}

function render(md) {
  KS.length = 0;
  const lines = md.split('\n').map(line => line.replace(/\r$/, ''));
  const out = [];
  let i = 0;
  let pidx = 0;
  while (i < lines.length) {
    const ln = lines[i];
    if (/^```/.test(ln)) {
      i++;
      const buf = [];
      while (i < lines.length && !/^```/.test(lines[i])) { buf.push(esc(lines[i])); i++; }
      i++;
      out.push('<pre><code>' + buf.join('\n') + '</code></pre>');
      continue;
    }
    if (/^\s*\|/.test(ln)) {
      const rows = [];
      while (i < lines.length && /^\s*\|/.test(lines[i])) { rows.push(lines[i].trim()); i++; }
      const cells = (r) => r.replace(/^\||\|$/g, '').split('|').map(s => inline(s.trim()));
      const head = cells(rows[0]);
      let body = rows.slice(2).map(r => '<tr>' + cells(r).map(c => '<td>' + c + '</td>').join('') + '</tr>').join('');
      out.push('<table><thead><tr>' + head.map(c => '<th>' + c + '</th>').join('') + '</tr></thead><tbody>' + body + '</tbody></table>');
      continue;
    }
    const h = ln.match(/^(#{1,6})\s+(.*)$/);
    if (h) {
      const lv = Math.min(h[1].length + 1, 6);
      let attrs = '';
      if (lv === 3 && /^\s*[一二三四五六七八九十]+、/.test(h[2])) {
        pidx++;
        attrs = ' id="p' + pidx + '"';
      }
      out.push('<h' + lv + attrs + '>' + inline(h[2]) + '</h' + lv + '>'); i++; continue;
    }
    if (/^<\/?(details|summary)[\s>]/.test(ln.trim())) { out.push(ln.trim()); i++; continue; }
    if (/^>\s?/.test(ln)) {
      const bq = [];
      while (i < lines.length && /^>\s?/.test(lines[i])) { bq.push(inline(lines[i].replace(/^>\s?/, ''))); i++; }
      out.push('<blockquote>' + bq.map(x => '<p>' + x + '</p>').join('') + '</blockquote>');
      continue;
    }
    if (/^[-*]\s+/.test(ln) || /^\d+\.\s+/.test(ln)) {
      const ordered = /^\d+\.\s+/.test(ln);
      const tag = ordered ? 'ol' : 'ul';
      const items = [];
      while (i < lines.length && (/^[-*]\s+/.test(lines[i]) || /^\d+\.\s+/.test(lines[i]))) {
        items.push('<li>' + inline(lines[i].replace(/^([-*]|\d+\.)\s+/, '')) + '</li>'); i++;
      }
      out.push('<' + tag + '>' + items.join('') + '</' + tag + '>');
      continue;
    }
    if (/^---+$/.test(ln.trim())) { out.push('<hr>'); i++; continue; }
    if (ln.trim() === '') { i++; continue; }
    out.push('<p>' + inline(ln) + '</p>'); i++;
  }
  return out.join('\n').replace(/\u0003(\d+)\u0004/g, (m, i) => KS[+i] || '');
}

const HEAD = `<!DOCTYPE html>
<html lang="zh-CN"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>__T__</title><style>:root{--bg:#fff;--fg:#1f2329;--mut:#8a939f;--line:#e4e7ec;--acc:#2f5bea}
*{box-sizing:border-box}
body{margin:0;background:#f6f7f9;color:var(--fg);font:15px/1.8 -apple-system,"Segoe UI","PingFang SC","Microsoft YaHei",sans-serif}
.w{max-width:880px;margin:0 auto;background:var(--bg);padding:30px 34px 70px;min-height:100vh}
nav{display:flex;gap:16px;font-size:13px;padding-bottom:14px;border-bottom:1px solid var(--line);margin-bottom:22px;flex-wrap:wrap}
nav a{color:var(--acc);text-decoration:none}
nav a:hover{text-decoration:underline}
h1{font-size:25px;margin:0 0 8px;line-height:1.4}
h2{font-size:19px;margin:26px 0 10px;padding-bottom:6px;border-bottom:1px solid var(--line)}
h3{font-size:16px;margin:20px 0 8px}
h4{font-size:15px;margin:16px 0 6px}
p{margin:8px 0}
blockquote{margin:12px 0;padding:8px 16px;border-left:3px solid #c7d2fe;background:#eef2ff;color:#3730a3;border-radius:0 8px 8px 0}
blockquote p{margin:4px 0}
ul,ol{margin:8px 0;padding-left:24px}
li{margin:3px 0}
code{background:#f1f3f6;border-radius:4px;padding:1px 5px;font-size:13px;font-family:Consolas,"Cascadia Code",monospace}
pre{background:#0f172a;color:#e2e8f0;border-radius:10px;padding:14px 16px;overflow:auto;font-size:13px;line-height:1.6}
pre code{background:none;color:inherit;padding:0;font-size:13px}
table{border-collapse:collapse;width:100%;margin:10px 0;font-size:13.5px}
th,td{border:1px solid var(--line);padding:6px 10px;text-align:left}
th{background:#f8fafc}
hr{border:0;border-top:1px solid var(--line);margin:20px 0}
a{color:var(--acc)}
</style><link rel="stylesheet" href="../assets/katex/katex.min.css"></head><body><div class="w"><nav>__NAV__</nav><div class="content">`;

const noteFiles = fs.readdirSync('md').filter(f => /^class\d{3}\.md$/.test(f)).sort();
const args = process.argv.slice(2);
const check = args[0] === '--check';
const requested = check ? args.slice(1) : args;
const files = requested.length ? requested : noteFiles;
const ALL = noteFiles.map(f => parseInt(f.slice(5, 8), 10));
let n = 0;
for (const f of files) {
  const name = P.basename(f);
  if (!noteFiles.includes(name)) throw new Error('Unknown lesson file: ' + f);
  const no = name.slice(5, 8);
  const md = fs.readFileSync(P.join('md', name), 'utf8').replace(/^\uFEFF/, '');
  const m = md.match(/^#\s+(.*)$/m);
  const title = m ? m[1].trim() : ('class' + no);
  const body = md.replace(/^#\s+.*\n?/, '');
  let nav = '<a href="../路线.html#l' + no + '">← 学习路线</a>';
  const iv = parseInt(no, 10);
  const pos = ALL.indexOf(iv);
  const prev = pos > 0 ? ALL[pos - 1] : null;
  const next = pos >= 0 && pos < ALL.length - 1 ? ALL[pos + 1] : null;
  if (prev != null) nav += ' <a href="class' + String(prev).padStart(3, '0') + '.html">← 上一集</a>';
  if (next != null) nav += ' <a href="class' + String(next).padStart(3, '0') + '.html">下一集 →</a>';
  const rendered = HEAD.replace('__T__', esc(title)).replace('__NAV__', nav) + '\n<h2>' + esc(title) + '</h2>\n' + render(body) + '\n</div></div></body></html>';
  const html = execFileSync('python', ['-B', P.join('tools', 'update-source-links.py'), '--render-note', no], {
    input: rendered, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024,
  });
  const output = P.join('notes', 'class' + no + '.html');
  if (!check) fs.writeFileSync(output, html);
  n++;
}
console.log(check ? 'checked rendering for' : 'rendered', n, 'notes');
