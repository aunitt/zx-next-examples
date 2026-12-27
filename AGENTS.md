# Working on the examples

- Work on a feature branch. Review the changes locally before pushing, address findings and rerun the checks. Open a pull request into `main` and leave the merge to the maintainer.
- Run `make test` from the repository root. Inspect the rendered frames for any changed example. Keep each example independently buildable.
- Treat the PNGs under each `tests/` directory as reviewed expectations. For intentional visual changes, check the new captures under `build/` before updating references and explain the changes in the pull request.
