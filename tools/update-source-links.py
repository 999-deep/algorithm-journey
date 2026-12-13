"""Point generated HTML's existing C++ source links at the UTF-8 preview."""

from pathlib import Path
import posixpath
import re
from urllib.parse import quote

ROOT = Path(__file__).resolve().parents[1]
SOURCE_LINK = re.compile(
    r'''(?P<opening><a\b[^<>]*?\bhref\s*=\s*)(?P<quote>["'])'''
    r'''(?P<path>(?:\./|\.\./)?cpp/class[0-9]{3}/[A-Za-z0-9_.-]+\.cpp)(?P=quote)''',
    re.IGNORECASE,
)


def update(page: Path) -> int:
    text = page.read_bytes().decode('utf-8')
    base = page.parent.relative_to(ROOT).as_posix()
    viewer = posixpath.relpath('source.html', base)

    def preview(match: re.Match) -> str:
        target = posixpath.normpath(posixpath.join(base, match['path']))
        if not target.startswith('cpp/') or not (ROOT / target).is_file():
            return match[0]
        url = f"{viewer}?file={quote(target, safe='/')}"
        return f"{match['opening']}{match['quote']}{url}{match['quote']}"

    result, _ = SOURCE_LINK.subn(preview, text)
    if result == text:
        return 0
    page.write_bytes(result.encode('utf-8'))
    return result.count(f'{viewer}?file=cpp/') - text.count(f'{viewer}?file=cpp/')


def main() -> None:
    pages = list(ROOT.glob('*.html'))
    for directory in ('notes', 'jishi'):
        pages.extend((ROOT / directory).glob('*.html'))
    changes = [update(page) for page in pages]
    print(f'Updated {sum(count > 0 for count in changes)} pages and {sum(changes)} source links.')


if __name__ == '__main__':
    main()
