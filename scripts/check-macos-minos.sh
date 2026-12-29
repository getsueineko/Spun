#!/bin/bash
# Verify a built Spun.app against the supported macOS minimum.
# Usage: check-macos-minos.sh [bundle] [max-minos]
set -euo pipefail

bundle="${1:-build/Spun.app}"
limit="${2:-15.0}"

if [[ ! -d "$bundle/Contents" ]]; then
    echo "ERROR: app bundle not found: $bundle" >&2
    exit 1
fi
if [[ ! "$limit" =~ ^[0-9]+(\.[0-9]+)*$ ]]; then
    echo "ERROR: invalid minimum macOS version: $limit" >&2
    exit 1
fi
for tool in file otool; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "ERROR: required macOS tool not found: $tool" >&2
        exit 1
    fi
done
if [[ ! -x /usr/libexec/PlistBuddy ]]; then
    echo "ERROR: required macOS tool not found: /usr/libexec/PlistBuddy" >&2
    exit 1
fi

plist="$bundle/Contents/Info.plist"
if [[ ! -f "$plist" ]]; then
    echo "ERROR: missing $plist" >&2
    exit 1
fi
declared="$(/usr/libexec/PlistBuddy -c 'Print :LSMinimumSystemVersion' "$plist" 2>/dev/null || true)"

version_gt() {
    awk -v a="$1" -v b="$2" 'BEGIN {
        na = split(a, aa, "."); nb = split(b, bb, ".");
        n = (na > nb) ? na : nb;
        for (i = 1; i <= n; i++) {
            x = (i <= na ? aa[i] : 0) + 0;
            y = (i <= nb ? bb[i] : 0) + 0;
            if (x > y) exit 0;
            if (x < y) exit 1;
        }
        exit 1;
    }'
}

if [[ ! "$declared" =~ ^[0-9]+(\.[0-9]+)*$ ]]; then
    echo "ERROR: LSMinimumSystemVersion is '${declared:-<missing>}', expected numeric version '$limit'" >&2
    exit 1
fi
if version_gt "$declared" "$limit" || version_gt "$limit" "$declared"; then
    echo "ERROR: LSMinimumSystemVersion is '$declared', expected '$limit'" >&2
    exit 1
fi

checked=0
violations=0
while IFS= read -r -d '' path; do
    type="$(file -b "$path" 2>/dev/null || true)"
    [[ "$type" == *Mach-O* ]] || continue
    checked=$((checked + 1))
    versions="$(otool -arch all -l "$path" 2>/dev/null | awk '
        /^[[:space:]]*cmd LC_BUILD_VERSION/ { mode = "build"; platform = ""; next }
        /^[[:space:]]*cmd LC_VERSION_MIN_MACOSX/ { mode = "legacy"; next }
        /^[[:space:]]*cmd / { mode = ""; next }
        mode == "build" && /^[[:space:]]*platform[[:space:]]/ { platform = $2; next }
        mode == "build" && /^[[:space:]]*minos[[:space:]]/ { if (platform == "1") print $2; mode = ""; next }
        mode == "legacy" && /^[[:space:]]*version[[:space:]]/ { print $2; mode = ""; next }
    ' || true)"
    if [[ -z "$versions" ]]; then
        echo "ERROR: Mach-O has no macOS minimum version: $path" >&2
        violations=$((violations + 1))
        continue
    fi
    while IFS= read -r version; do
        [[ -n "$version" ]] || continue
        if [[ ! "$version" =~ ^[0-9]+(\.[0-9]+)*$ ]]; then
            echo "ERROR: unparseable minimum macOS version '$version' in $path" >&2
            violations=$((violations + 1))
            continue
        fi
        if version_gt "$version" "$limit"; then
            echo "ERROR: $path targets macOS $version, newer than $limit" >&2
            violations=$((violations + 1))
        fi
    done <<< "$versions"
done < <(find "$bundle/Contents" -type f -print0)

if (( violations > 0 )); then
    echo "FAILED: $violations minimum macOS version violation(s) (limit $limit)" >&2
    exit 1
fi
if (( checked == 0 )); then
    echo "ERROR: no Mach-O files found under $bundle/Contents" >&2
    exit 1
fi
echo "OK: checked $checked Mach-O file(s) and Info.plist (minimum macOS $limit)"
