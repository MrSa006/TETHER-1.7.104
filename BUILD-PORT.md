# Building TETHER 1.1.0 for Skyrim 1.7.104

## Requirements
- Windows and Visual Studio/MSVC with the C++ workload.
- xmake 3.0 or later and Git.
- CommonLibSSE-NG v9.1.0, exact commit `a898f469851c464d05137bb74b069dd234897643`, with submodules.

The original central launcher failed because the shared builder was absent.
The actual successful build used xmake directly; no central script is required.

## Dependency source and build commands

Clone the matching dependency and keep its license and exception files intact.
The OpenVR git submodule must resolve to `60eb187801956ad277f1cae6680e3a410ee0873b` (v1.0.15).

Open PowerShell in the port project root, then run:

```powershell
$toolchain = Join-Path (Split-Path -Parent $PWD.Path) "_toolchain"
New-Item -ItemType Directory -Force -Path $toolchain | Out-Null
$commonlib = Join-Path $toolchain "CommonLibSSE-NG-v9.1.0"
# Clone only if the directory does not already exist.
if (!(Test-Path $commonlib)) {
    git clone --recursive https://github.com/alandtse/CommonLibSSE-NG.git $commonlib
}
git -C $commonlib checkout a898f469851c464d05137bb74b069dd234897643
git -C $commonlib submodule update --init --recursive
git -C $commonlib rev-parse HEAD
git -C $commonlib status --short
$env:SKSE_TOOLCHAIN_ROOT = $toolchain
xmake f -c -y -p windows -a x64 -m releasedbg --skyrim_se=n --skyrim_ae=y --skyrim_vr=n
xmake build -y
```

Output: `build/windows/x64/releasedbg/TETHER.dll`. Use the original mod's
required runtime assets separately; this project is source, not a playable mod.

The xmake commands are the commands used for the successful port build on
25 December 2026. The new standalone BAT launcher wraps those commands;
this wrapper has not been independently executed here. A bit-for-bit rebuild
of the Nexus DLL has not been verified. Historical documentation and CMake
files are retained for upstream context; xmake is the documented release build
route. The local Git tag and working tree were checked on 27 December 2026.

CommonLibSSE-NG source: https://github.com/alandtse/CommonLibSSE-NG/tree/a898f469851c464d05137bb74b069dd234897643
