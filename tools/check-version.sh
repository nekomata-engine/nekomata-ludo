#!/bin/sh
# The library says its version in one line, and a version that has a tag (v0.1.0) never changes:
# a game's copy names it, so two libraries may not share one.
set -eu
cd "$(dirname "$0")/.."

version=$(sed -n 's/^-- Version \([0-9]*\.[0-9]*\.[0-9]*\)\.$/\1/p' libs/nekomata/nekomata.ludo)
if [ -z "$version" ]; then
    echo "libs/nekomata/nekomata.ludo has no line such as '-- Version 0.1.0.'" >&2
    exit 1
fi
if git rev-parse -q --verify "refs/tags/v$version" >/dev/null &&
    ! git diff --quiet "v$version" -- libs/nekomata; then
    echo "libs/nekomata is not what v$version is: give it another version" >&2
    exit 1
fi
