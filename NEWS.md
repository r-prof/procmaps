<!-- NEWS.md is maintained by https://fledge.cynkra.com, contributors should not edit this file -->

# procmaps 0.0.5.9045 (2026-12-03)

## Chore

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/46987028053


# procmaps 0.0.5.9044 (2026-11-28)

## Chore

- Tidy DESCRIPTION with usethis::use_tidy_description() (#76).

## Continuous integration

- Sync the workflows with cynkra/cynkratemplate (#75).


# procmaps 0.0.5.9043 (2026-11-27)

## Continuous integration

- Sync the workflows with cynkra/cynkratemplate (#74).


# procmaps 0.0.5.9042 (2026-10-11)

## Chore

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/38032817743


# procmaps 0.0.5.9041 (2026-09-29)

## Chore

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/36387947848


# procmaps 0.0.5.9040 (2026-09-27)

## Bug fixes

### ci

- Restore the custom `after-install` action (#73).

## Continuous integration

- Run coverage checks after pkgdown push.

## Uncategorized

- Feat(ci): Render `README.md` and `index.md` in CI (cynkra/cynkratemplate#118).


# procmaps 0.0.5.9039 (2026-09-26)

## Documentation

- Record the memory map so the README can be rendered (#68).

- Break lines at meaning boundaries (#67).

- Drop the branch from the coverage badge (#66).

- Add a `pak::pak()` development install to the README (#65).

## Uncategorized

- Refactor(ci): Serve the revdep scripts with the actions instead of copying them (cynkra/cynkratemplate#149).

- Feat(ci): Run R-hub checks on every `cran-*` push, through `rhub-setup` and `rhub-check` actions (cynkra/cynkratemplate#145).

- Feat(ci): Report coverage on pull requests from this repository (cynkra/cynkratemplate#146).

- Ci: Bound every job with `timeout-minutes` (cynkra/cynkratemplate#144).

- Fix(revdep2): Let a slice with no packages check nothing instead of failing (cynkra/cynkratemplate#150).

- Feat: Build a binary package in every check job and share it as an artifact (cynkra/cynkratemplate#141).

- Fix(ci): Collect the fleet's workflow fixes after the move to central actions (cynkra/cynkratemplate#139).


# procmaps 0.0.5.9038 (2026-09-13)

## Chore

- Remove Copilot setup steps.

## Uncategorized

- Refactor(ci): Serve the actions from this repository instead of copying them (cynkra/cynkratemplate#121).

- Refactor(ci): Move every script out of the workflows and into a named action (cynkra/cynkratemplate#120).

- Refactor(ci): Make an action of what the workflows say more than once.

- Refactor(ci): Move every script that could change out of the workflows.

- Refactor(ci): Extract the last three scripts, which only a named action can hold.

- Fix(ci): Keep the raw name expression out of the running job's step list (cynkra/cynkratemplate#119).

- Fix(fledge): Push the bump to the default branch wherever that is allowed (cynkra/cynkratemplate#117).

- Fix(ci): Make a failing `rcc` run say what failed, and link to it (cynkra/cynkratemplate#115).

- Fix(ci): Exempt deprecation warnings from the roxygenize warning gate (cynkra/cynkratemplate#114).


# procmaps 0.0.5.9037 (2026-09-13)

## Features

### ci

- Align the `revdep2`, `revdep4` and `revdepx` subsystems with `rigraph`.

## Uncategorized

- Perf(revdepx): Compile the revdeps' checks through ccache.

- Fix(ci): Survive an archived CRAN package, and install it from where it still lives.

- Ci: Fail the roxygenize step on roxygen2 warnings (#111).


# procmaps 0.0.5.9036 (2026-09-05)

## Bug fixes

### ci

- Backport kit fixes from `rigraph`, `duckdb-r` and `dm`.


# procmaps 0.0.5.9035 (2026-08-08)

## Continuous integration

- Wrap the commit status update into an action.

- Route ccache through one-word compiler wrappers on Unix.

- Name every step and restore the log entry `setup-pandoc` swallows.


# procmaps 0.0.5.9034 (2026-08-06)

## Continuous integration

- Add sharded `revdep2` workflow.

## Uncategorized

- Ci: Harden `workflow_run` workflows against untrusted pull requests (#106).

- Ci: Pin third-party actions to commits and let Renovate keep them pinned (#105).


# procmaps 0.0.5.9033 (2026-08-05)

## Chore

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/30974956170

## Continuous integration

- Remove unused pr-commands workflow.

## Uncategorized

- Ci: Give every workflow and job an explicit `permissions` block (#103).

- Ci: Pass workflow context through the environment, not into script text (#102).

- Ci: Add a Windows arm64 (`windows-11-arm`) check on R-release (#99).


# procmaps 0.0.5.9032 (2026-07-28)

- Ci: Run all smoke-test checks even when one fails (#97).

- Ci: Apply matrix `env` vars in the workflow, not in custom actions (#95).

- Ci: Link the responsible workflow run in snapshot update PRs (#96).


# procmaps 0.0.5.9031 (2026-07-25)

## Continuous integration

- Lock down `format-suggest` egress (audit → block).


# procmaps 0.0.5.9030 (2026-07-24)

## Bug fixes

### ci

- Emit empty package matrix when there are no (rev)deps.

## Uncategorized

- Ci: Harden `format-suggest` against `pull_request_target` pwn requests (#93).


# procmaps 0.0.5.9029 (2026-07-22)

## Continuous integration

- Run on Ubuntu 26.04.

- Align workflows with template.


# procmaps 0.0.5.9028 (2026-05-24)

## Continuous integration

- Update ccache-action reference.

- Bump action version.


# procmaps 0.0.5.9027 (2026-05-16)

- Ci: Unify fledge.yaml across cynkratemplate and fledge (#86).


# procmaps 0.0.5.9026 (2026-05-13)

## Chore

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/25775086445

- Add ccache to `.gitignore` and `.Rbuildignore`.

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/25774948081

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/25713989414

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/25651408165

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/25622097232

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/25620191327

## Continuous integration

- Create snapshot update PR against correct branch.

- Add reference to `/apply-patch` workflow in commit message.

- Clarify rationale for not deploying on schedule.

- Only run fledge on pushes to main.


# procmaps 0.0.5.9025 (2026-05-10)

## Continuous integration

- Tweak fledge workflow and ccache action.


# procmaps 0.0.5.9024 (2026-05-07)

## Chore

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/25416788902


# procmaps 0.0.5.9023 (2026-05-06)

## Continuous integration

- Cosmetics.

- Bump action versions.

- Install clang-format-21.

- Align fledge workflow.

- Harmonize.


# procmaps 0.0.5.9022 (2026-01-14)

## Continuous integration

- Fix comment (#64).

- Tweaks (#63).

- Test all R versions on branches that start with cran- (#62).


# procmaps 0.0.5.9021 (2025-11-17)

## Continuous integration

- Install binaries from r-universe for dev workflow (#61).


# procmaps 0.0.5.9020 (2025-11-12)

## Chore

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/17451415477

- Auto-update from GitHub Actions.

  Run: https://github.com/r-prof/procmaps/actions/runs/14636204166

## Continuous integration

- Fix reviewdog and add commenting workflow (#60).

- Use workflows for fledge (#59).

- Sync (#58).

- Use reviewdog for external PRs (#57).

- Cleanup and fix macOS (#56).

- Format with air, check detritus, better handling of `extra-packages` (#55).

- Enhance permissions for workflow (#54).

- Permissions, better tests for missing suggests, lints (#53).

- Only fail covr builds if token is given (#52).

- Always use `_R_CHECK_FORCE_SUGGESTS_=false` (#51).

- Correct installation of xml2 (#50).

- Explain (#49).

- Add xml2 for covr, print testthat results (#48).

- Fix (#47).

- Sync (#46).


# procmaps 0.0.5.9019 (2025-01-09)

## Chore

- IDE.

## Testing

- Fix tests if tibble is not installed.


# procmaps 0.0.5.9018 (2024-12-09)

## Continuous integration

- Avoid failure in fledge workflow if no changes (#45).


# procmaps 0.0.5.9017 (2024-12-08)

## Continuous integration

- Fetch tags for fledge workflow to avoid unnecessary NEWS entries (#44).


# procmaps 0.0.5.9016 (2024-12-07)

## Continuous integration

- Use larger retry count for lock-threads workflow (#43).


# procmaps 0.0.5.9015 (2024-11-28)

## Continuous integration

- Ignore errors when removing pkg-config on macOS (#42).


# procmaps 0.0.5.9014 (2024-11-27)

## Continuous integration

- Explicit permissions (#41).


# procmaps 0.0.5.9013 (2024-11-26)

## Continuous integration

- Use styler from main branch (#40).


# procmaps 0.0.5.9012 (2024-11-25)

## Continuous integration

- Need to install R on Ubuntu 24.04 (#39).

- Use Ubuntu 24.04 and styler PR (#37).


# procmaps 0.0.5.9011 (2024-11-22)

## Continuous integration

  - Correctly detect branch protection (#36).


# procmaps 0.0.5.9010 (2024-11-18)

## Continuous integration

  - Use stable pak (#35).


# procmaps 0.0.5.9009 (2024-11-11)

## Continuous integration

  - Trigger run (#34).
    
      - ci: Trigger run
    
      - ci: Latest changes


# procmaps 0.0.5.9008 (2024-10-28)

## Continuous integration

  - Use pkgdown branch (#33).
    
      - ci: Use pkgdown branch
    
      - ci: Updates from duckdb
    
      - ci: Trigger run


# procmaps 0.0.5.9007 (2024-09-15)

## Continuous integration

  - Install via R CMD INSTALL ., not pak (#32).
    
      - ci: Install via R CMD INSTALL ., not pak
    
      - ci: Bump version of upload-artifact action


# procmaps 0.0.5.9006 (2024-08-31)

## Chore

  - Auto-update from GitHub Actions.
    
    Run: https://github.com/r-prof/procmaps/actions/runs/10425482568

  - Auto-update from GitHub Actions.
    
    Run: https://github.com/r-prof/procmaps/actions/runs/10200112202

  - Auto-update from GitHub Actions.
    
    Run: https://github.com/r-prof/procmaps/actions/runs/9728441193

  - Auto-update from GitHub Actions.
    
    Run: https://github.com/r-prof/procmaps/actions/runs/9691619452

## Continuous integration

  - Install local package for pkgdown builds.

  - Improve support for protected branches with fledge.

  - Improve support for protected branches, without fledge.

  - Sync with latest developments.

  - Use v2 instead of master.

  - Inline action.

  - Use dev roxygen2 and decor.

  - Fix on Windows, tweak lock workflow.

  - Avoid checking bashisms on Windows.

  - Better commit message.

  - Bump versions, better default, consume custom matrix.

  - Recent updates.


# procmaps 0.0.5.9005 (2024-04-03)

- Internal changes only.


# procmaps 0.0.5.9004 (2023-10-09)

- Internal changes only.


# procmaps 0.0.5.9003 (2023-03-24)

- Internal changes only.


# procmaps 0.0.5.9002 (2023-02-17)

- Internal changes only.


# procmaps 0.0.5.9001 (2023-01-22)

## Chore

- Fix Windows checks (#30).

## Uncategorized

- Merge branch 'docs'.


- Merged cran-0.0.5 into main.



# procmaps 0.0.5.9000 (2023-01-19)

## Chore

- Fix compiler warnings (@Antonov548, #29).

- Change maintainer e-mail address.


# procmaps 0.0.5 (2023-01-19)

## Chore

- Fix compiler warnings (@Antonov548, #29).

- Change maintainer e-mail address.


# procmaps 0.0.4 (2021-10-01)

- Fix failing test on macOS (#27).


# procmaps 0.0.3 (2020-09-21)

- Fix compilation on Solaris (#25).


# procmaps 0.0.2 (2020-09-20)

## Portability

- Fix test failures on Fedora (#21).
- `SystemRequirements` are no longer specified in `DESCRIPTION` (#22).
- Remove configuration and unnecessary code for better portability (#20).
- Hard-coding dylib extension because on the Mac it's `libR.dylib` but `<package>.so`.
- Fix tests on Solaris which seems to have statically linked `libR` (#14).

## Features

- Use `stringsAsFactors = FALSE` (#19).
- New `path_is_libr()` (#16).
- Addresses are returned as 16-digit hex numbers (#15).
- `procmap_get()` gets ellipsis argument for extensibility (#13).


# procmaps 0.0.1 (2020-09-03)

Initial release.

- `procmap_get()` returns a data frame with the address space map of the current process.
