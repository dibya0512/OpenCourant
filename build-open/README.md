# OpenCourant built with the open reader and no closed file

This branch is the source of the OpenCourant build that runs the explicit
dynamics analysis of our hosted simulation service. It is published under
the AGPL-3.0, as section 13 requires. It is OpenCourant at
`b86362f3e70a24fd6bc0d7b0cfdfaf8dd810d592` plus:

1. **The open reader accepts input version 2612.** The commit "Open reader:
   accept input version 2612 (fixes #46)" on this branch. It is also offered
   upstream as a pull request.
2. **No H3D writer and no closed library.** `no_h3d/apply.py` removes the
   H3D glue, `extlib/h3d` and `extlib/hm_reader`, and stops the starter
   reading H3D files for checksums. `no_h3d/no_h3d.c` stands in for the
   writer's entry points: each does nothing, and the loader reports the
   writer as absent. Results are read from the `/ANIM` and `/TH` files.
3. **`build_open.sh`** builds the open reader, then the starter with
   `-DUSE_OPEN_READER=1` and the legacy part-API / no-rigid-body-from-part
   options (issue #47), then the SMP engine. It replaces
   `load_extlib.py` with a no-op so that later steps don't fetch the closed
   libraries again. It fails if any closed file is left in the tree.
4. **`collect.sh`** gathers the programs, the keyword files
   (`hm_cfg_files`), the two converters from
   [OpenCourant/Tools](https://github.com/OpenCourant/Tools) at
   `1b6bb9200ee7dca899e61c18bd982c3fb1c72fd1` (built with `-DLINUX`), and the
   licences into one folder.

## Build

On Linux x86-64 with git, cmake, make, g++, gfortran, python3 and unzip:

```bash
git clone -b open-build <this repository> /oc
git clone https://github.com/OpenCourant/Tools.git /tools
git -C /tools checkout 1b6bb9200ee7dca899e61c18bd982c3fb1c72fd1
chmod +x /oc/build-open/*.sh /oc/reader/build_script.bash
/oc/build-open/build_open.sh "$(nproc)"
/oc/build-open/collect.sh /oc /tools /opt/opencourant
```

`build_open.sh` expects the tree at `/oc`.
