# Contributing to Language Workspace

Thanks for your interest. A few ground rules up front.

## Governance: not a democracy

This is a **benevolent-dictator** project. The maintainer
([@IssaAboudi](https://github.com/IssaAboudi)) has final say on what lands in
the core codebase. Decisions are made by the maintainer, not by vote.

If you disagree with a decision, that's fine — **fork it**. Forks are
explicitly welcome and encouraged. The license (GPL-3.0-or-later) requires
forks to stay open, which is intentional.

## What we welcome

- Bug reports (with reproduction steps)
- Documentation and typo fixes
- Translations
- Tests
- **Modules/plugins** — dictionary providers, NLP analyzers, etc. (see below)

## What to expect pushback on

- Large core rewrites or architecture changes
- Scope creep into the current release
- Changes to the project's direction

For anything non-trivial, open an issue and propose the idea *before* writing
code.

## Modules & plugins (post-v1)

Language-specific dictionary providers and NLP analyzers are planned to live
as **optional modules**, not in the core. The design is still being worked out
(post v1.0.0) — the core app is the focus until then. When the module system
lands, it will be the lowest-friction way to contribute without touching core
code.

## How to contribute

1. Fork the repository.
2. Branch off `develop` (never commit directly to `develop` or `main`).
3. Make your change with focused commits.
4. Link the ticket (`ARA-###`) in your PR if one exists.
5. Open a pull request against `develop`.

PRs are squash-merged: one commit per PR. Use conventional-commit style
(`feat(ARA-22): …`, `fix: …`, `docs: …`) to match the history.

## Sign-off (DCO)

Add a sign-off line to your commit to confirm you have the right to contribute
the code:

```bash
git commit -s
```

Make it automatically appended on every commit by:

```bash
git config --global commit.signoff true
```

## License

By contributing to the core, you agree that your contribution is licensed under
the project's license (GPL-3.0-or-later). Do not add third-party code under an
incompatible license.
