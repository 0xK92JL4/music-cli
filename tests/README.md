# Tests

The project uses [doctest](https://github.com/doctest/doctest) for unit and
integration tests. The test framework is provided by the system rather than
vendored into this repository.

## Dependencies

On Arch Linux:

```sh
sudo pacman -S --needed doctest sqlite
```

The project also needs a C++17 compiler and GNU make, as it does for the normal
build.

If doctest is installed in a non-standard include directory, pass the directory
that contains `doctest/doctest.h`:

```sh
make test DOCTEST_DIR=/path/to/include
```

Initial tests cover argument parsing, ranking, matching, integer parsing,
text width, filesystem operations, SQLite and song repository behavior.

## Running tests

Run the complete suite:

```sh
make test
```

List registered test cases:

```sh
make test-list
```

Pass doctest command-line options through `TEST_ARGS`:

```sh
make test TEST_ARGS="--test-suite=Matcher"
make test TEST_ARGS="--no-breaks --success"
```

The test executable is built at `build/bin/music-cli-tests`. Its object files
are kept separately under `build/test-obj`, so test builds do not overwrite the
normal application objects.

## Adding a test

Create a `.cpp` file under `tests/unit/` or `tests/integration/`, include
`<doctest/doctest.h>`, and add `TEST_CASE` blocks. Test files are discovered
recursively by the Makefile; no source list needs to be updated.

`tests/test_main.cpp` defines `DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN`. Do not
repeat that macro in other test files.

Integration tests should use `TestSupport::TempDir` from
`tests/support/TempDir.h` for temporary filesystem state. Never point tests at
your real music library or your normal application database.
