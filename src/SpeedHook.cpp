#include "PCH.h"
#include "SpeedHook.h"
#include "TetherController.h"

namespace TETHER
{
	void SpeedHook::Install(std::uintptr_t a_address)
	{
		auto& trampoline = SKSE::GetTrampoline();
		// Validated by HookValidation.h before installing any hook.
		_original = trampoline.write_call<5>(a_address, Thunk);
		logger::info("SpeedHook installed (SetMaximumMovementSpeed)"sv);
	}

	float SpeedHook::Thunk(RE::Actor* a_actor)
	{
		const float original = _original(a_actor);
		return original * TetherController::GetSingleton()->GetSpeedMultiplierFor(a_actor);
	}
}
