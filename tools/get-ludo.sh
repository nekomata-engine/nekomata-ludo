#!/bin/sh
# Puts ludo in FOLDER at the commit that LUDO_COMMIT names, or leaves it if it is there.
#
#   tools/get-ludo.sh FOLDER
set -eu

commit=$(cat "$(dirname "$0")/../LUDO_COMMIT")
folder=$1

[ -d "$folder/.git" ] || git init -q "$folder"
if [ "$(git -C "$folder" rev-parse -q --verify HEAD || true)" != "$commit" ]; then
    git -C "$folder" fetch -q --depth 1 https://github.com/ludo-lang/ludo.git "$commit"
    git -C "$folder" checkout -q --detach FETCH_HEAD
fi
