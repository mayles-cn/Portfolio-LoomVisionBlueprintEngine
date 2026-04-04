---
name: annotate-code-in-chinese
description: Add, rewrite, translate, or standardize Chinese comments in source code while preserving behavior and project conventions. Use when Codex needs to add concise Chinese comments to non-obvious logic, convert existing English comments or boilerplate headers into Chinese or remove them, annotate complex control flow for Chinese-speaking maintainers, or keep code comments consistent across C, C++, Qt, Python, JavaScript, TypeScript, and similar codebases.
---

# Annotate Code In Chinese

## Workflow

1. Read the target files first and identify whether the request is to add, translate, rewrite, condense, or remove comments.
2. Preserve program behavior, formatting, and naming. Do not change logic just to make comments easier to write.
3. Add comments only where they provide real value: intent, invariants, lifecycle, ownership, side effects, tricky conditions, protocol assumptions, or non-obvious tradeoffs.
4. Skip comments that merely restate syntax or repeat a symbol name.

## Comment Style

- Use simplified Chinese.
- Keep comments concise, technical, and directly tied to the code below them.
- Prefer the existing comment style already used by the file, such as `//` or `/* ... */`.
- Place comments immediately above the block or line they explain unless an inline comment is clearly better.
- Use terminology consistently inside one file. Do not switch between multiple Chinese translations for the same concept.

## What To Comment

- Explain why a branch exists, not just what the branch checks.
- Explain assumptions around threading, object lifetime, ownership, caching, serialization, network state, or UI event order when relevant.
- Explain magic numbers, sentinel values, conversion rules, and compatibility workarounds.
- For public APIs, comment the contract and caller expectations.
- For internal helpers, comment the purpose and constraints only when the implementation is not self-evident.

## What To Avoid

- Do not narrate obvious assignments, loops, or getter/setter behavior.
- Do not add banner comments, author/date headers, or decorative separators unless the user explicitly asks for them.
- Do not translate third-party license text or legal notices unless explicitly requested.
- Do not introduce inaccurate comments to fill space. If the intent is unclear, inspect more context before editing.

## Editing Rules

- Keep the code edit scope limited to comments unless the user explicitly asks for functional changes too.
- When replacing existing English comments, preserve any important technical meaning that was present in the original text.
- When removing boilerplate headers such as `Created by ...`, delete them cleanly instead of replacing them with empty comment blocks.
- If source encoding, tooling, or repository conventions suggest Chinese text may be unsafe, verify first before introducing non-ASCII comments.

## Output Expectations

- Prefer a sparse commenting style over dense annotation.
- After editing, summarize which files received Chinese comments and whether any ambiguous logic was left uncommented due to insufficient context.
