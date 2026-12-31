# TETHER 1.2.0 corresponding source and build instructions

The source for the unchanged tested profile-beta DLL is supplied with its OAR JSONs and the exact CommonLibSSE-NG source used for release:
- CommonLibSSE-NG v9.1.0, alandtse commit a898f469851c464d05137bb74b069dd234897643 (clean working tree).
- Dependencies included as the original xmake download/source archives: DirectXMath 2024.02, DirectXTK 24.2.0, spdlog v1.16.0, and SimpleIni v4.25.
- Xmake recipe copies from xmake-repo commit af2d671f14118127445993d8cb0fed5a0de70c1d are provided for reproducibility. These are original archives, not compiled binaries.
- The OpenVR submodule is not included because the released DLL has VR disabled and does not link it.
- No game assets, binaries, private settings, test animation experiments, PDB/debug outputs, or user logs are included.

## Build (Windows PowerShell)
Requires xmake >=3.0, Microsoft Visual Studio C++ (release was built using VS 2026), and Windows SDK.
Extract this archive into a writable directory. Open PowerShell in its root directory, then:

    $env:SKSE_TOOLCHAIN_ROOT = Join-Path (Get-Location) '_toolchain'
    xmake f -c -y -p windows -a x64 -m releasedbg --skyrim_se=n --skyrim_ae=y --skyrim_vr=n --rex_ini=n --rex_json=n --rex_toml=n --skse_xbyak=n --skse_patch_safety=y
    xmake build -y -j 4

Output is build/windows/x64/releasedbg/TETHER.dll. Xmake normally downloads matching dependency versions or uses its own cache. The original source archives and package recipes are also supplied under dependencies/; unpack or configure them as an xmake package cache if building without network access. The older CMake configuration is retained for source reference; Xmake is the validated entry point. A new independent build of this source ZIP has not been performed; the released DLL is byte-for-byte the game-tested Profile Beta artifact and matches the existing Xmake build output. Do not enable automatic deploy in a live game.

The runtime update is an overlay package: users must have the original TETHER base animations. Neither this archive nor the public update includes third-party HKX artwork. See the MIT license, CommonLib GPL-3.0-or-later and linking exception, and API notices carried with this source.
