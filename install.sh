#!/bin/sh
# SPDX-FileCopyrightText: 2026 Hashibutogarasu
# SPDX-License-Identifier: BSD-2-Clause

set -eu

source_dir="$(cd "$(dirname "$0")" && pwd)"
flake="${MODERN_APP_MENU_FLAKE:-git+file://$source_dir}"
package="modern-applications-menu-all"

if ! command -v nix >/dev/null 2>&1; then
    printf 'nix is required\n' >&2
    exit 1
fi

export NIX_CONFIG="experimental-features = nix-command flakes
${NIX_CONFIG:-}"

profile() {
    if [ -n "${NIX_PROFILE:-}" ]; then
        mkdir -p "$(dirname "$NIX_PROFILE")"
        nix profile "$@" --profile "$NIX_PROFILE"
    else
        nix profile "$@"
    fi
}

installed="$(profile list 2>/dev/null | sed 's/\x1b\[[0-9;]*m//g' | awk -v package="$package" '/^Name:/ { name = $2 } index($0, package) { print name }')"
for name in $installed; do
    profile remove "$name"
done
profile add --refresh "${flake}#default"

if command -v kbuildsycoca6 >/dev/null 2>&1; then
    kbuildsycoca6 >/dev/null 2>&1 || true
fi

if [ "${1:-}" != "--no-restart" ] && command -v systemctl >/dev/null 2>&1; then
    systemctl --user restart plasma-kded6.service || true
    systemctl --user restart plasma-plasmashell.service || true
fi
