# Contributing

## Workflow

1. Create a branch from `main`.
2. Make one logical change per commit.
3. Build and test: `bash scripts/build.sh debug`
4. Format changed C++ files: `clang-format -i <files>`
5. Open a pull request.

## Commit messages

Use [Conventional Commits](https://www.conventionalcommits.org): `feat`, `fix`, `test`, `docs`,
`build`, `refactor`, `perf`, `chore`.

## Code

- C++20, no compiler extensions.
- Declarations in `include/chess/`, implementations in `src/`, tests in `tests/`.
- Correctness before speed.
- Do not document features that do not exist yet.
