#!/bin/bash
# Installs the newest Organum build (AU and VST3) for the current user.
# Run in Terminal:  curl -fsSL https://raw.githubusercontent.com/enemy-alias/hyalophone/main/install.sh | bash
# A file fetched with curl is not quarantined by macOS, so no "Open Anyway" step is needed.
set -e
BASE="https://github.com/enemy-alias/hyalophone/releases/latest/download"
COMP="$HOME/Library/Audio/Plug-Ins/Components"
VST3="$HOME/Library/Audio/Plug-Ins/VST3"
TMP="$(mktemp -d)"
mkdir -p "$COMP" "$VST3"
echo "Downloading Organum..."
curl -fsSL "$BASE/ORGANUM-AU.zip" -o "$TMP/au.zip"
curl -fsSL "$BASE/ORGANUM-VST3.zip" -o "$TMP/vst3.zip"
# remove every earlier copy, including the old name, so Logic sees one plug-in only
rm -rf "$COMP/Organum.component" "$COMP/HYALOPHONE.component" "$VST3/Organum.vst3" "$VST3/HYALOPHONE.vst3"
# a copy in the Mac-wide folder has the same ID and hides this one from Logic
for OLD in /Library/Audio/Plug-Ins/Components/Organum.component /Library/Audio/Plug-Ins/Components/HYALOPHONE.component /Library/Audio/Plug-Ins/VST3/Organum.vst3 /Library/Audio/Plug-Ins/VST3/HYALOPHONE.vst3; do
  if [ -e "$OLD" ]; then echo "Removing an older copy in the Mac-wide folder (your password is needed): $OLD"; sudo rm -rf "$OLD" < /dev/tty; fi
done
ditto -x -k "$TMP/au.zip" "$COMP/"
ditto -x -k "$TMP/vst3.zip" "$VST3/"
xattr -dr com.apple.quarantine "$COMP/Organum.component" "$VST3/Organum.vst3" 2>/dev/null || true
rm -rf "$TMP"
# make macOS read the plug-in list again
killall -9 AudioComponentRegistrar 2>/dev/null || true
echo "Checking the plug-in..."
if auval -v aumu Hyal Intm > /tmp/organum-auval.txt 2>&1 && grep -q "AU VALIDATION SUCCEEDED" /tmp/organum-auval.txt; then
  echo "Organum $(defaults read "$COMP/Organum.component/Contents/Info" CFBundleShortVersionString 2>/dev/null) installed and validated. Open Logic."
else
  echo "Installed, but the check failed. The last lines of the report:"; tail -8 /tmp/organum-auval.txt
fi
