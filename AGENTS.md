# Working with this Diversion repository

This repository uses Diversion for version control. Use the `dv` CLI to manage it.
Repository metadata lives in `.diversion/`; do not edit it manually.

## Basic workflow

Run commands from the repository directory:

```sh
dv status                         # Check the branch, local changes, and sync status
dv diff                           # Inspect uncommitted changes
dv branch                         # List branches
dv branch -c feature-name         # Create and switch to a feature branch
dv branch-name                    # Confirm the current branch before committing
dv commit -a -m "Describe the change"  # Commit all pending changes
dv log                            # View commit history
dv checkout main --take-changes   # Switch branches; keep uncommitted changes with you
dv merge feature-name --into main # Merge the feature branch into the target branch
dv review "Describe the change" --into main # Open a review for the current branch
```

Use the repository's actual target branch name in place of `main`. Open a review
from your feature branch before merging, and follow the team's review process.
Inspect `dv diff` before `commit -a`: it includes all pending changes, including
changes made by other people or agents in this workspace.

## Sync and safe changes

- Diversion automatically syncs files and commits with the cloud; no manual
  push or pull is needed. File sync does not replace committing your work.
- `dv checkout` without a flag asks a question when the workspace has uncommitted
  changes, which blocks a non-interactive run. Always pass `--take-changes`,
  `--shelve-changes`, or `--discard-changes`; see `dv help checkout`.
- Add an external merge tool with `dv merge-tool add`; see `dv help merge-tool`.
  When merging, if `dv merge-tool` lists tools, pass
  `--conflict_resolution merge-tool` so Diversion can run them on conflicting
  files instead of merging them by hand.
- Use `.dvignore` for files that should not be tracked.
- Do not discard changes, delete branches, or merge work without authorization.

## Parallel agents

Give each agent that works in parallel its own worktree: a second checkout of
this repository with its own workspace. Agents then cannot see or overwrite
each other's uncommitted changes.

```sh
dv worktree add -b task-name          # Create a worktree on a new branch task-name; it prints the worktree path
dv worktree list                      # List this repository's worktrees
dv worktree remove <path>             # Delete a worktree and its workspace; refuses if it has uncommitted changes
```

- Work only in the worktree path. The shell can return to the original
  directory after each command, so start every command with
  `cd <worktree path> &&`, and use absolute paths for file edits.
- The worktree is outside this directory, so file edits there may need the
  user's approval. In Claude Code, after the first worktree exists, the user
  can run `/add-dir` once on the `diversion-worktrees` directory next to this
  one.
- Commit in the worktree, on its own branch. Merge into the target branch only
  when asked.
- Claude Code's `isolation: worktree` option works only with git or a
  WorktreeCreate hook. Without one, use the commands above.

## Call the Diversion API

`dv api` uses your CLI sign-in and prints the response body. For example,
`dv api '/repos?owned=true'` lists repositories you own. Use paths relative
to `/v0`, such as `/repos`. See `dv help api` for flags and the
[command reference](https://docs.diversion.dev/cmd-ref/api) for examples.

## More information

Run `dv help` to discover commands and `dv help <command>` for exact syntax and
options, especially before a command you have not used before.

Read https://docs.diversion.dev/llms.txt for the full documentation index, then
follow the relevant links for detailed guidance.
