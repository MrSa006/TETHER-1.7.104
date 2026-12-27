-- TETHER 1.1.0 / Skyrim AE 1.7.104.0 -- shared SKSE build standard.
set_xmakever("3.0.0")
local toolchain_root = os.getenv("SKSE_TOOLCHAIN_ROOT")
if not toolchain_root or toolchain_root == "" then
    raise("SKSE_TOOLCHAIN_ROOT is not set. Run Build-1.7.104.bat.")
end
local commonlib_root = path.join(toolchain_root, "CommonLibSSE-NG-v9.1.0")
if not os.isfile(path.join(commonlib_root, "xmake.lua")) then
    commonlib_root = path.join(toolchain_root, "CommonLibSSE-NG-1.7.104-ref")
end
if not os.isfile(path.join(commonlib_root, "xmake.lua")) then
    raise("Shared Skyrim 1.7.104 CommonLibSSE-NG checkout not found.")
end
includes(commonlib_root)
set_project("TETHER")
set_version("1.1.0")
set_license("GPL-3.0-or-later")
set_languages("c++23")
set_warnings("allextra")
add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")
add_requires("simpleini v4.25")
-- No commonlibsse-ng.plugin rule: main.cpp owns the exact-runtime declaration.
target("TETHER")
    set_kind("shared")
    add_deps("commonlibsse-ng")
    add_packages("simpleini")
    add_includedirs("src")
    add_files("src/*.cpp", "src/API/*.cpp")
    add_headerfiles("src/**.h", "src/**.hpp")
    set_pcxxheader("src/PCH.h")
    add_cxxflags("/utf-8", "/permissive-", "/Zc:preprocessor", {tools = "cl"})
    add_shflags("/Brepro", "/PDBALTPATH:%_PDB%", {force = true})
    add_syslinks("user32", "version", "shell32", "ole32", "advapi32")
