#pragma once
#include <Windows.h>
#include <cstdint>
#include <cstring>
#include <cstddef>

namespace TETHER
{
    // Verified against the supplied 1.7.104.0 executable and format-5 Address Library.
    inline constexpr std::size_t kUpdateVtableIndex = 0xAD;
    struct HookSites {
        std::uintptr_t speedCall{};
        std::uintptr_t playerVtable{};
    };

    inline bool ReadMemory(std::uintptr_t address, void* out, std::size_t size)
    {
        if (!address || !out || !size) return false;
        MEMORY_BASIC_INFORMATION mbi{};
        if (::VirtualQuery(reinterpret_cast<const void*>(address), &mbi, sizeof(mbi)) != sizeof(mbi) ||
            mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) {
            return false;
        }
        const auto base = reinterpret_cast<std::uintptr_t>(mbi.BaseAddress);
        if (address < base || address - base >= mbi.RegionSize || size > mbi.RegionSize - (address - base)) {
            return false;
        }
        // All inspected memory is expected to be readable game image memory.
        const DWORD protection = mbi.Protect & 0xFF;
        if (protection != PAGE_READONLY && protection != PAGE_READWRITE && protection != PAGE_WRITECOPY &&
            protection != PAGE_EXECUTE_READ && protection != PAGE_EXECUTE_READWRITE && protection != PAGE_EXECUTE_WRITECOPY) {
            return false;
        }
        std::memcpy(out, reinterpret_cast<const void*>(address), size);
        return true;
    }

    // A validated vtable slot may already point to another SKSE DLL. Only
    // accept a committed executable image address belonging to a loaded DLL;
    // do not accept unowned, non-executable, or guard-page pointers.
    inline bool ValidateExistingUpdateHook(std::uintptr_t address)
    {
        MEMORY_BASIC_INFORMATION mbi{};
        if (!address || ::VirtualQuery(reinterpret_cast<const void*>(address), &mbi, sizeof(mbi)) != sizeof(mbi) ||
            mbi.State != MEM_COMMIT || mbi.Type != MEM_IMAGE ||
            (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) {
            return false;
        }
        const DWORD protection = mbi.Protect & 0xFF;
        if (protection != PAGE_EXECUTE && protection != PAGE_EXECUTE_READ &&
            protection != PAGE_EXECUTE_READWRITE && protection != PAGE_EXECUTE_WRITECOPY) {
            return false;
        }
        HMODULE module{};
        if (!::GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCSTR>(address), &module) || !module || module == ::GetModuleHandleW(nullptr)) {
            return false;
        }
        char path[1024]{};
        const DWORD length = ::GetModuleFileNameA(module, path, static_cast<DWORD>(sizeof(path)));
        if (!length || length >= sizeof(path)) return false;
        const char* name = std::strrchr(path, '\\');
        name = name ? name + 1 : path;
        // Avoid treating a pointer into our own DLL as a chainable prior hook.
        HMODULE self{};
        if (!::GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCSTR>(&ValidateExistingUpdateHook), &self) || module == self) {
            return false;
        }
        logger::warn("PlayerUpdateHook: existing executable hook in {} at {:X}; preserving and chaining previous function"sv,
            name, address);
        return true;
    }

    inline bool ResolveAndValidateHooks(HookSites& sites)
    {
        // These are the exact 1.7.104 AE IDs, not SE/VR guesses.
        REL::Relocation<std::uintptr_t> speedFunction{ REL::ID(37943) };
        REL::Relocation<std::uintptr_t> speedOriginal{ REL::ID(19664) };
        REL::Relocation<std::uintptr_t> playerVtable{ REL::ID(208040) };
        REL::Relocation<std::uintptr_t> updateOriginal{ REL::ID(40447) };
        sites.speedCall = speedFunction.address() + 0x51;
        sites.playerVtable = playerVtable.address();
        std::uint8_t bytes[5]{};
        if (!ReadMemory(sites.speedCall, bytes, sizeof(bytes)) || bytes[0] != 0xE8) {
            logger::critical("SpeedHook: invalid/unreadable CALL opcode at {:X}; no patch"sv, sites.speedCall);
            return false;
        }
        std::int32_t displacement{};
        std::memcpy(&displacement, bytes + 1, sizeof(displacement));
        const auto target = static_cast<std::uintptr_t>(static_cast<std::intptr_t>(sites.speedCall + 5) + displacement);
        if (target != speedOriginal.address()) {
            logger::critical("SpeedHook: CALL target mismatch (actual {:X}, expected {:X}); possible existing hook"sv,
                target, speedOriginal.address());
            return false;
        }
        std::uintptr_t previousUpdate{};
        const auto slot = sites.playerVtable + kUpdateVtableIndex * sizeof(std::uintptr_t);
        if (!ReadMemory(slot, &previousUpdate, sizeof(previousUpdate))) {
            logger::critical("PlayerUpdateHook: unreadable slot 0xAD; no patch"sv);
            return false;
        }
        if (previousUpdate == updateOriginal.address()) {
            logger::info("PlayerUpdateHook verified: vtable ID 208040 slot 0xAD -> ID 40447"sv);
        } else if (!ValidateExistingUpdateHook(previousUpdate)) {
            logger::critical("PlayerUpdateHook: unsafe or unrecognized target (actual {:X}, expected {:X}); no patch"sv,
                previousUpdate, updateOriginal.address());
            return false;
        }
        logger::info("SpeedHook verified: ID 37943 + 0x51 -> ID 19664"sv);
        return true;
    }
}
