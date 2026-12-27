# VS Code C++ snippets

Generate a workspace snippet file from a checkout.

```sh
mkdir -p .vscode
python3 tools/editor_snippets.py .vscode/cp.code-snippets
```

The release ZIP also includes `editor/cp.code-snippets`. Copy it to `.vscode/cp.code-snippets` in your contest workspace.

In a C++ file, type a prefix such as `cp-wavelet-matrix` and select the snippet. Prefixes use the header filename without `.hpp`, replace underscores with hyphens, and start with `cp-`. Use **Insert Snippet** from the command palette if inline suggestions are disabled.

Insert snippets at file scope, before `main`. Each includes its maintained dependencies and license. Existing include guards let multiple snippets share a dependency in the same file. Compile with C++17.

For a solution that already uses local library includes, [bundle the source](practice.md) to make it standalone.
