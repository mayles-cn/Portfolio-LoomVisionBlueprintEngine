---
name: node-design-sync
description: Drive node architecture changes by using the repository root nodeplan.md as the source of truth. Use when requests involve adding/removing/refactoring node parent groups, child nodes, node input/output types, node responsibilities, or registry/palette organization in this project.
---

# Node Design Sync

## Core Rule

Always read and follow `nodeplan.md` in the repository root before designing or changing nodes.

## Workflow

1. Read `nodeplan.md` and identify the target parent group and child node entries.
2. If the user request is not present in `nodeplan.md`, add planning entries first and mark them `未实现`.
3. Align implementation with current project structure:
- Node registry grouping in `src/MainWindow.cpp` (`registerDataModels()`).
- Node implementations in `src/Nodes/*`.
- Node palette presentation in `src/CustomWidgets/DragableTreeOfNodes.cpp`.
4. Implement or adjust code only after the plan entry is defined.
5. After code changes, update `nodeplan.md` status (`未实现 / 部分实现 / 已实现`) and relevant fields.

## Design Constraints

- Keep parent/child node relationships clear and stable.
- Keep node I/O typing explicit and consistent with existing data models.
- Prefer incremental, composable nodes over monolithic nodes.
- Preserve backward compatibility where possible; if breaking changes are required, update `nodeplan.md` notes.

## Definition Of Done

Before finishing a node-design task:
1. Confirm `nodeplan.md` reflects the final design and status.
2. Confirm registry grouping and node palette behavior match the updated plan.
3. Report implemented vs unimplemented nodes clearly in the task summary.
