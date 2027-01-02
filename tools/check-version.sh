#!/bin/sh
# Each library says its version in one line, and a version that has a tag never changes: a game's copy
# names it, so two libraries may not share one. nekomata's tags are v0.1.0 and so on, and those of
# another library have its name in front: anim-v0.1.0.
set -eu
cd "$(dirname "$0")/.."

check() {
    library=$1 tag=$2
    version=$(sed -n 's/^-- Version \([0-9]*\.[0-9]*\.[0-9]*\)\.$/\1/p' "libs/$library/$library.ludo")
    if [ -z "$version" ]; then
        echo "libs/$library/$library.ludo has no line such as '-- Version 0.1.0.'" >&2
        exit 1
    fi
    if git rev-parse -q --verify "refs/tags/$tag$version" >/dev/null &&
        ! git diff --quiet "$tag$version" -- "libs/$library"; then
        echo "libs/$library is not what $tag$version is: give it another version" >&2
        exit 1
    fi
}

check nekomata v
check anim anim-v
