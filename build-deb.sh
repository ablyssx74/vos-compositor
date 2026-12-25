#!/bin/sh
# usage: build-deb.sh VERSION APP_SERVER SHIM_SO APPEARANCE OUTDIR  (run where dpkg-deb exists: the V\OS build host)
set -eu
[ $# = 5 ] || { sed -n '2p' "$0"; exit 2; }
VER=$1; BIN=$2; SHIM=$3; APPEARANCE=$4; OUT=$5
HERE=$(cd "$(dirname "$0")" && pwd)
R=$(mktemp -d)
trap 'rm -rf "$R"' EXIT
chmod 755 "$R"
mkdir -p "$R/DEBIAN" "$R/system/servers" "$R/system/preferences" "$R/usr/bin" "$R/usr/lib/vos-composite" "$R/usr/share/doc/vos-compositor"
install -m 755 "$BIN" "$R/system/servers/app_server"
# the Appearance window with the Effects tab, built from the same source as app_server
install -m 755 "$APPEARANCE" "$R/system/preferences/Appearance"
install -m 755 "$SHIM" "$R/usr/lib/vos-composite/vos_composite_shim.so"
install -m 755 "$HERE/vos-composite" "$R/usr/bin/vos-composite"
install -m 644 "$HERE/README.md" "$R/usr/share/doc/vos-compositor/README"
sed "s/@VERSION@/$VER/" "$HERE/pkg/control" > "$R/DEBIAN/control"
for f in preinst postinst postrm; do install -m 755 "$HERE/pkg/$f" "$R/DEBIAN/$f"; done
mkdir -p "$OUT"
dpkg-deb --root-owner-group --build "$R" "$OUT/vos-compositor_${VER}_amd64.deb"
