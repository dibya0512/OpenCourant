#!/usr/bin/env bash
# OpenCourant built with the in-tree open reader and without the H3D writer: no closed library or header is read.
set -euo pipefail
root=/oc
jobs=${1:-$(nproc)}
python3 "$root/Compiling_tools/script/load_extlib.py"
python3 "$(dirname "$0")/no_h3d/apply.py" "$root"
# The reader's script and both cmake builds fetch extlib again, which would bring the closed files back: it is fetched already.
printf 'import sys\nsys.exit(0)\n' > "$root/Compiling_tools/script/load_extlib.py"
cd "$root/reader" && ./build_script.bash -arch=linux64 -nt="$jobs"
cmake -S "$root/starter" -B "$root/starter/cbuild" \
    -Darch=linux64_gf -Dprecision=dp -Ddebug=0 -DEXEC_NAME=starter_linux64_gf -DUSE_OPEN_READER=1 \
    -DHM_READER_LEGACY_INCLUDE_API=ON -DHM_READER_LEGACY_PART_API=ON \
    -DHM_READER_NO_RBODIES_FROM_RIGID_PARTS=ON -DHM_READER_NO_STRUCTURED_ALE=ON
cmake --build "$root/starter/cbuild" --parallel "$jobs"
cmake -S "$root/engine" -B "$root/engine/cbuild" \
    -Darch=linux64_gf -Dprecision=dp -Ddebug=0 -DMPI=smp -DEXEC_NAME=engine_linux64_gf
cmake --build "$root/engine/cbuild" --parallel "$jobs"
ls -la "$root/exec"
ldd "$root/exec/starter_linux64_gf" | grep -i -E "reader|apr" || true
! find "$root" -iname "*h3dwriter*" -o -iname "*h3dreader*" -o -iname "*hm_reader*.so" -o -iname "h3dpublic*" | grep . || { echo "closed files left"; exit 1; }
