#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Charles Vestal
# Publish the standalone web app into a sibling static site's checkout ($SITE), commit and push.
#   web/app/publish.sh ["message"]
set -e
cd "$(dirname "$0")/../.."
SITE="${SITE:?set SITE to the static site's git checkout}"
[ -d "$SITE/.git" ] || { echo "no site checkout at $SITE (set SITE)"; exit 1; }
sh web/app/build.sh
node tests/host/app_test.mjs app/build/app/amb.wasm
git -C "$SITE" pull -q --ff-only
mkdir -p "$SITE/vibe"
cp app/build/app/index.html app/build/app/worklet.js app/build/app/amb.wasm "$SITE/vibe/"
SHA=$(git rev-parse --short HEAD)
git -C "$SITE" add vibe
if git -C "$SITE" diff --cached --quiet; then echo "site: vibe unchanged"; exit 0; fi
git -C "$SITE" commit -q -m "${1:-Vibe Wizard web app} (fm1-wizard $SHA)"
git -C "$SITE" push -q
echo "published: $SITE/vibe/ (fm1-wizard $SHA)"
