#!/usr/bin/env bash
# What the explicit worker runs, gathered from a built OpenCourant tree into one folder:
# the starter and the engine with the open reader's library, the keyword files that reader is
# driven by, the project's two result converters, and the licences.
set -euo pipefail
root=${1:-/oc}
tools=${2:-/tools}
dist=${3:-/opt/opencourant}
mkdir -p "$dist/bin" "$dist/licences"
cp "$root"/exec/* "$dist/bin/"
cp -r "$root/hm_cfg_files" "$dist/hm_cfg_files"
# -DLINUX: without it the converters read the files' bytes the wrong way round.
g++ -O2 -DLINUX -o "$dist/bin/anim_to_vtk" "$tools/output_converters/anim_to_vtk/src/anim_to_vtk.cpp"
gcc -O2 -DLINUX -o "$dist/bin/th_to_csv" "$tools/output_converters/th_to_csv/src/th_to_csv.c" -lm
for f in "$dist"/bin/*_linux64_gf; do
    ldd "$f" | awk -v r="$root" 'index($3, r) == 1 { print $3 }' | xargs -r -I{} cp -n {} "$dist/bin/"
done
cp "$root"/LICENSE* "$root"/COPYRIGHT* "$dist/licences/" 2>/dev/null || true
cp -r "$root/extlib/license" "$dist/licences/extlib" 2>/dev/null || true
(git -C "$root" rev-parse HEAD 2>/dev/null || echo unknown) > "$dist/VERSION"
# Nothing closed may be in what ships.
! find "$dist" -iname "*h3dwriter*" -o -iname "*h3dreader*" -o -iname "*hm_reader*.so" -o -iname "h3dpublic*" | grep . || { echo "closed files in $dist"; exit 1; }
ls -la "$dist/bin"
