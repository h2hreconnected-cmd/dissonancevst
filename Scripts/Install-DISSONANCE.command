#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$PWD"
[[ $(uname -s) == Darwin ]] || { echo 'macOS only'; exit 1; }
LOG="$HOME/Desktop/DISSONANCE-08.3.3-install.log"
exec > >(tee -a "$LOG") 2>&1
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
trap 'echo "Installation failed. See $LOG"; read -r -p "Press Enter to close" _ || true' ERR
printf '\nDISSONANCE 1.2 ALPHA / BUILD 08.3.3 macOS PREVIEW\n'
if pgrep -x 'FL Studio' >/dev/null; then echo 'Close FL Studio first.'; read -r -p 'Press Enter to close' _; exit 1; fi
printf 'Use only bundles downloaded from your trusted DISSONANCE GitHub Actions run.\n'
read -r -p 'Install, locally sign and remove quarantine from these plugins only? [y/N] ' answer
[[ "$answer" == y || "$answer" == Y ]] || exit 0
found=0
for format in VST3 AU; do
  if [[ $format == VST3 ]]; then name=DISSONANCE.vst3; folder=VST3; else name=DISSONANCE.component; folder=Components; fi
  archive="$ROOT/DISSONANCE-08.3.3-macOS-$format.zip"
  source="$ROOT/$name"
  if [[ -f "$archive" ]]; then
    mkdir -p "$TMP/$format"
    ditto -x -k "$archive" "$TMP/$format"
    source="$TMP/$format/$name"
  fi
  [[ -d "$source" ]] || { echo "Missing $format bundle; skipping."; continue; }
  found=1
  stage="$TMP/stage-$format/$name"
  mkdir -p "$(dirname "$stage")"
  ditto "$source" "$stage"
  exe=$(/usr/libexec/PlistBuddy -c 'Print CFBundleExecutable' "$stage/Contents/Info.plist")
  [[ "$exe" != */* && -n "$exe" ]]
  binary="$stage/Contents/MacOS/$exe"
  lipo -info "$binary"
  lipo "$binary" -verify_arch x86_64 arm64
  codesign --force --sign - "$stage"
  codesign --verify --deep --strict --verbose=2 "$stage"
  xattr -dr com.apple.quarantine "$stage" 2>/dev/null || true
  dest="$HOME/Library/Audio/Plug-Ins/$folder/$name"
  mkdir -p "$(dirname "$dest")"
  if [[ -e "$dest" || -L "$dest" ]]; then
    backup="$HOME/Library/Application Support/DISSONANCE/Installer Backups/$(date +%Y%m%d-%H%M%S)-$$/$folder"
    mkdir -p "$backup"
    mv "$dest" "$backup/"
    echo "Previous bundle backed up: $backup"
  fi
  ditto "$stage" "$dest"
  codesign --verify --deep --strict --verbose=2 "$dest"
  echo "Installed: $dest"
  if [[ -e "/Library/Audio/Plug-Ins/$folder/$name" ]]; then echo "WARNING: system-wide duplicate exists: /Library/Audio/Plug-Ins/$folder/$name"; fi
done
if [[ $found == 0 ]]; then echo 'No plugin bundles found. Place the original VST3/AU ZIP files beside this script.'; read -r -p 'Press Enter to close' _; exit 1; fi
echo 'Done. Open FL Studio and rescan plugins with errors. Installation does not guarantee loading.'
read -r -p 'Press Enter to close' _
