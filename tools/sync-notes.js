const fs = require('node:fs');
const path = require('node:path');
const { execFileSync } = require('node:child_process');
const readline = require('node:readline/promises');

process.chdir(path.resolve(__dirname, '..'));

function git(args, showOutput = false) {
  return execFileSync('git', args, { encoding: 'utf8', stdio: showOutput ? 'inherit' : 'pipe' });
}

async function main() {
  const preview = process.argv[2] === '--preview';
  if (process.argv.length > 2 && !preview) throw new Error('可选参数是 --preview。');
  if (!preview) {
    if (git(['branch', '--show-current']).trim() !== 'main') {
      throw new Error('请先切换到 main 分支。');
    }
    git(['fetch', 'origin', 'main'], true);
    const behind = git(['rev-list', '--count', 'HEAD..origin/main']).trim();
    if (behind !== '0') {
      throw new Error('GitHub 有更新。请先在 Git 客户端合并远程改动，再重新同步。');
    }
  }

  const changed = new Set([
    ...git(['diff', '--name-only', '--no-renames', '-z', 'HEAD']).split('\0'),
    ...git(['ls-files', '--others', '--exclude-standard', '-z']).split('\0'),
  ]);
  const markdown = [...changed].filter(file => /^md\/class\d{3}\.md$/.test(file));
  const cpp = [...changed].filter(file => /^cpp\/class\d{3}\/[\w.-]+\.cpp$/.test(file));
  const notes = markdown.map(file => file.replace(/^md\//, 'notes/').replace(/\.md$/, '.html'));
  // 工具脚本、路线锚点配置、根目录页面和页面资源也一起同步，否则线上/他人重建会与本地不一致。
  const tools = [...changed].filter(file => /^tools\/[\w.-]+\.(js|py|json)$/.test(file));
  const jishi = [...changed].filter(file => /^jishi\/[\w.-]+\.json$/.test(file));
  const pages = [...changed].filter(file => !file.includes('/') && file.endsWith('.html'));
  const topics = [...changed].filter(file => /^notes\/topics\/[\w.-]+\.html$/.test(file));
  const assets = [...changed].filter(file => /^assets\/[\w.-]+\.(json|css)$/.test(file));
  const files = [...new Set([...markdown, ...cpp, ...notes, ...topics, ...tools, ...jishi, ...assets, ...pages])];
  const deleted = [...markdown, ...cpp, ...tools, ...jishi, ...assets, ...pages, ...topics].filter(file => !fs.existsSync(file));
  if (deleted.length) throw new Error('这些源文件已被删除或改名，请先核对对应的网页入口。\n' + deleted.join('\n'));

  if (markdown.length) {
    execFileSync(process.execPath, ['tools/build-notes.js', ...markdown], { stdio: 'inherit' });
  }
  execFileSync('python', ['-B', 'tools/update-source-links.py', '--check'], { stdio: 'inherit' });
  if (preview) return;

  const ahead = git(['log', '--oneline', 'origin/main..HEAD']).trim();
  if (files.length === 0 && !ahead) {
    console.log('没有需要同步的笔记、源码、工具、资源或页面。');
    return;
  }
  if (files.length) console.log('本次同步的文件\n' + files.join('\n'));
  if (ahead) console.log('待推送的本地提交\n' + ahead);
  const input = readline.createInterface({ input: process.stdin, output: process.stdout });
  const answer = await input.question('输入 y 同步到 GitHub（直接回车可退出） ');
  input.close();
  if (answer.trim().toLowerCase() !== 'y') return;

  if (files.length) {
    git(['add', '--', ...files], true);
    git(['commit', '--only', '-m', '同步笔记、源码、工具、资源与页面', '--', ...files], true);
  }
  git(['push', 'origin', 'HEAD:main'], true);
  console.log('已同步到 GitHub。');
}

main().catch(error => {
  console.error(error.stderr?.trim() || error.message);
  process.exitCode = 1;
});
