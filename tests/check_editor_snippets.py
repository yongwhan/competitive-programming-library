# SPDX-License-Identifier: MIT
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from bundle import INCLUDE, LOCAL_INCLUDE, bundle
from editor_snippets import escape_literal, render


def expand(line):
    return re.sub(r"\\([\\$}])", r"\1", line)


def main():
    literal = r'\\ $1 ${0:placeholder} }'
    assert escape_literal(literal) == r'\\\\ \$1 \${0:placeholder\} \}'
    assert expand(escape_literal(literal)) == literal
    snippets = json.loads(render())
    headers = sorted(INCLUDE.rglob("*.hpp"))
    assert len(snippets) == len(headers)
    for path in headers:
        header = path.relative_to(INCLUDE).as_posix()
        prefix = "cp-" + path.stem.replace("_", "-")
        entry = snippets[prefix]
        assert entry["scope"] == "cpp" and entry["prefix"] == prefix
        expanded = [expand(line) for line in entry["body"]]
        assert not any(LOCAL_INCLUDE.fullmatch(line) for line in expanded)
        assert expanded == bundle([header], None).splitlines()
    if len(sys.argv) == 2:
        output = Path(sys.argv[1])
        if (output.parents[1] / "submissions").is_dir() or output.exists():
            assert output.read_text(encoding="utf-8") == render()
    print(f"VS Code snippets match {len(headers)} standalone headers.")


if __name__ == "__main__":
    main()
