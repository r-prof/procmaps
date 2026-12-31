<!-- NEWS.md is maintained by https://fledge.cynkra.com, contributors should not edit this file -->

# procmaps 0.0.6 (2027-01-07)

## Bug fixes

- The native routine is now registered with `R_forceSymbols()`, which resolves a new NOTE from `R CMD check` on R-devel, "Please ensure forceSymbols = TRUE" (#86).

## Documentation

- The README states the goals and non-goals of the package (#69).

- The README shows a recorded memory map instead of the map of the process that rendered it, so its output no longer changes with every render (#68).

- The README installs the development version with `pak::pak()` (#65).

## Testing

- The tests pass when tibble is not installed.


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
