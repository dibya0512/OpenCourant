"""Take the H3D writer and the closed reader out of an OpenCourant source tree before it is built.

Deletes the glue that reads Siemens' H3D headers (engine and common_source h3d_build_cpp), the closed
libraries and headers themselves (extlib/h3d, extlib/hm_reader), and the starter's reading of H3D files for
checksums; puts no_h3d.c in the glue's place. Run after load_extlib.py, before cmake."""
import re
import shutil
import sys
from pathlib import Path

root, here = Path(sys.argv[1]), Path(__file__).parent
for d in ("engine/source/output/h3d/h3d_build_cpp", "common_source/output/h3d/h3d_build_cpp", "extlib/h3d", "extlib/hm_reader"):
    shutil.rmtree(root / d)
for f in ("extlib/license/h3d_license.txt", "extlib/license/hm_reader_license.txt"):
    (root / f).unlink(missing_ok=True)
(root / "engine/source/output/h3d/h3d_build_cpp").mkdir()
shutil.copy(here / "no_h3d.c", root / "engine/source/output/h3d/h3d_build_cpp/no_h3d.c")

f = root / "starter/source/output/checksum/checksum_list.cpp"
t = f.read_text(encoding="utf-8")
t, n1 = re.subn(r"#include <h3dpublic_import\.h>\n", "", t)
t, n2 = re.subn(r"(void List_checksum::parse_h3d_files\(string directory, string rootname\) \{\n).*?(\n\}\n\n// -+\n// print_h3d_checksums)",
                r"\1  // Built without the H3D reader: H3D files are not parsed for checksums.\n  (void)directory; (void)rootname;\n  return;\2", t, flags=re.S)
t, n3 = re.subn(r'extern "C" \{\n  void h3dreaderlib_load_\(int \*IERROR\);\n\}\n', "", t)
assert (n1, n2, n3) == (1, 1, 1), (n1, n2, n3)
f.write_text(t, encoding="utf-8")
left = [str(p) for p in root.rglob("*") if p.is_file() and p.suffix in (".c", ".cpp", ".h", ".F", ".F90", ".txt", ".cmake")
        and ".git" not in p.parts and re.search(r"#include\s*[<\"]h3d(public_|_values)", p.read_text(encoding="utf-8", errors="replace"))]
assert not left, left
print("H3D writer and closed reader taken out;", "stubs:", (here / "no_h3d.c").read_text().count("\nvoid "))
