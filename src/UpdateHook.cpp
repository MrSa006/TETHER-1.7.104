#include "PCH.h"
#include "UpdateHook.h"
#include "TetherController.h"
#include "HookValidation.h"

namespace TETHER
{
	// PlayerCharacter::Update(float) at slot 0xAD was verified in 1.7.104.

	void PlayerUpdateHook::Install(std::uintptr_t a_address)
	{
		REL::Relocation<std::uintptr_t> vtbl{ a_address };
		_original = vtbl.write_vfunc(kUpdateVtableIndex, Thunk);
		logger::info("PlayerUpdateHook installed (vtable idx 0x{:X})"sv, kUpdateVtableIndex);
	}

	void PlayerUpdateHook::Thunk(RE::PlayerCharacter* a_this, float a_delta)
	{
		_original(a_this, a_delta);
		TetherController::GetSingleton()->OnUpdate(a_this, a_delta);
	}
}
