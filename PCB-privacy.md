# PCB release privacy check

- Before committing, review staged paths and diffs. Keep supplier order records, browser captures and local settings private.
- Inspect Gerber and ODB job metadata, spreadsheet authors and hidden sheets, embedded CAD paths, archive member names and image location tags.
- Resolve STEP references from the KiCad project directory and verify the assembly in the 3D viewer.
- Inspect the final fabrication ZIP after generating it. Verify the public copy contains only intended manufacturing data.
- Check existing hooks before enabling the staged scanner with `git config --local core.hooksPath .githooks` in each clone. It requires Python 3. Run `.githooks/pre-commit` to test staged files. It checks entire changed files and may flag existing data. Review matches locally.
