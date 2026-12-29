# SPDX-License-Identifier: MIT
"""Render the codebook's checked algorithm-choice exercises."""

from html import escape
import json

from bundle import ROOT
from catalog import judge_link, verification_label


PRACTICE_FILE = ROOT / "docs/algorithm-practice.json"


def load_exercises(catalog):
    groups = json.loads(PRACTICE_FILE.read_text(encoding="utf-8"))
    seen = set()
    for group, exercises in groups.items():
        if not exercises:
            raise ValueError(f"{group}: expected a practice exercise")
        for exercise in exercises:
            name = exercise["submission"]
            choices = exercise["choices"]
            if name in seen or name not in catalog["submissions"]:
                raise ValueError(f"{group}: duplicate or unknown practice submission {name}")
            seen.add(name)
            header = catalog["headers"].get(exercise["header"])
            if header is None or name not in header["submissions"]:
                raise ValueError(f"{name}: practice header must cover this submission")
            if (len(choices) < 2 or len({label for label, _ in choices}) != len(choices)
                    or not 0 <= exercise["answer"] < len(choices)
                    or not all(label and feedback for label, feedback in choices)):
                raise ValueError(f"{name}: invalid practice choices or answer")
    return groups


def render_exercise(exercise, spec, artifacts):
    name = exercise["submission"]
    answer = exercise["answer"]
    reference = exercise["header"].removesuffix(".hpp").replace("/", "-")
    href = escape(judge_link(name, spec))
    source, sample, expected = artifacts
    check_mode = " --oracle" if spec.get("oracle") else ""
    command = (f"python3 tools/contest.py init {name} /tmp/{name}\n"
               f"python3 tools/contest.py check {name} --source /tmp/{name}/main.cpp{check_mode}")
    choices = "".join(
        f'<label><input type="radio" name="choice" value="{i}" data-feedback="{escape(feedback)}" required>'
        f' {escape(label)}</label>\n'
        for i, (label, feedback) in enumerate(exercise["choices"])
    )
    return (
        f'<section class="exercise" id="practice-{name}">\n'
        f'<h3>{escape(exercise["title"])}</h3><p>{escape(exercise["prompt"])}</p>\n'
        f'<form data-practice="{name}" data-answer="{answer}" hidden>\n'
        f'<fieldset><legend>Choose an algorithm</legend>{choices}</fieldset>\n'
        '<button type="submit">Check choice</button> <span role="status"></span></form>\n'
        f'<details class="practice-answer"><summary>Worked answer</summary>\n'
        f'<p><strong>{escape(exercise["choices"][answer][0])}.</strong> {escape(exercise["proof"])}</p>\n'
        f'<p><a href="#{escape(reference)}" data-practice-reference>Open the algorithm reference</a></p>\n'
        f'<p>Try <a href="{href}">{escape(spec["title"])}</a> · {sample} · {expected}</p>\n'
        '<details><summary>Check your solution locally</summary>\n'
        '<button type="button" data-copy hidden>Copy commands</button>'
        f'<pre>{escape(command)}</pre><span role="status"></span><p>{escape(verification_label(spec))}</p></details>\n'
        f'<details><summary>Reference solution</summary><p>{source}</p></details>\n'
        '</details></section>\n'
    )


def render(catalog, artifact_links):
    groups = load_exercises(catalog)
    parts = [
        '<section id="practice" aria-labelledby="practice-title">',
        '<h2 id="practice-title">Algorithm practice</h2>',
        '<p>Choose an algorithm from the constraints, then try the checked problem.</p>',
        '<p id="practice-progress" role="status" hidden></p>',
    ]
    for group, exercises in groups.items():
        parts.append(f'<details class="practice-topic"><summary>{escape(group)}</summary>')
        for exercise in exercises:
            name = exercise["submission"]
            spec = catalog["submissions"][name]
            parts.append(render_exercise(exercise, spec, artifact_links(name, spec)))
        parts.append("</details>")
    parts.append("</section>")
    return "\n".join(parts) + "\n"


def script():
    return (ROOT / "tools/practice_codebook.js").read_text(encoding="utf-8")
