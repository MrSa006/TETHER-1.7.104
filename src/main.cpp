#include "PCH.h"
#include "InputHandler.h"
#include "UpdateHook.h"
#include "SpeedHook.h"
#include "TetherController.h"
#include "Settings.h"
#include "OARConditions.h"
#include "EquipEventSink.h"
#include "Prompt.h"
#include "UI.h"
#include "HookValidation.h"

namespace
{
	void InitializeLog()
	{
#ifndef NDEBUG
		auto sink = std::make_shared<spdlog::sinks::msvc_sink_mt>();
#else
		auto path = logger::log_directory();
		if (!path) {
			util::report_and_fail("Failed to find standard logging directory"sv);
		}
		*path /= "TETHER.log";
		auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path->string(), true);
#endif

#ifndef NDEBUG
		const auto level = spdlog::level::trace;
#else
		const auto level = spdlog::level::info;
#endif

		auto log = std::make_shared<spdlog::logger>("global log"s, std::move(sink));
		log->set_level(level);
		log->flush_on(level);

		spdlog::set_default_logger(std::move(log));
		spdlog::set_pattern("%g(%#): [%^%l%$] %v"s);
	}

	bool g_ready = false;

	void MessageHandler(SKSE::MessagingInterface::Message* a_msg)
	{
		if (!a_msg) return;
		switch (a_msg->type) {
		case SKSE::MessagingInterface::kPostLoad:
			// OAR expects custom-condition registration during kPostLoad (before
			// OAR itself scans OpenAnimationReplacer folders on kDataLoaded).
			TETHER::OARConditions::Register();
			break;
		case SKSE::MessagingInterface::kDataLoaded: {
			// Check again after other SKSE plugins have had a chance to install hooks.
			// Refuse to touch a modified/incorrect call site or vtable slot.
			if (g_ready) break;
			TETHER::HookSites sites{};
			if (!TETHER::ResolveAndValidateHooks(sites)) {
				logger::critical("TETHER disabled: hook validation failed; no hooks or input sinks installed"sv);
				break;
			}
			TETHER::Settings::GetSingleton()->Load();
			TETHER::PlayerUpdateHook::Install(sites.playerVtable);
			TETHER::SpeedHook::Install(sites.speedCall);
			TETHER::Prompt::Install();
			TETHER::UI::Install();
			TETHER::InputHandler::Register();
			TETHER::EquipEventSink::Register();
			g_ready = true;
			logger::info("kDataLoaded: TETHER ready"sv);
			break;
		}
		case SKSE::MessagingInterface::kPreLoadGame:
			if (!g_ready) break;
			// Tear down cleanly before save loads — otherwise cached bone pointers
			// and havok state become invalid across the load and we CTD.
			TETHER::TetherController::GetSingleton()->ForceRelease();
			TETHER::Prompt::Hide();
			break;
		default:
			break;
		}
	}
}

// The DLL uses game structures directly. Advertise only the verified runtime,
// not version-independent Address Library or no-struct compatibility.
SKSEPluginInfo(
    .Version = { 1, 1, 0, 0 },
    .Name = "TETHER",
    .Author = "legitassmotion",
    .StructCompatibility = SKSE::StructCompatibility::Dependent,
    .RuntimeCompatibility = { REL::Version{ 1, 7, 104, 0 } }
)

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
	if (!a_skse) return false;
	SKSE::Init(a_skse);
	InitializeLog();
	constexpr REL::Version targetRuntime{ 1, 7, 104, 0 };
	const auto runtime = a_skse->RuntimeVersion();
	logger::info("{} v{} - Skyrim 1.7.104 port; runtime {}"sv,
		Plugin::NAME, Plugin::VERSION.string(), runtime.string());
	if (runtime.pack() != targetRuntime.pack()) {
		logger::critical("Unsupported runtime {}; TETHER requires 1.7.104.0"sv, runtime.string());
		return false;
	}
	TETHER::HookSites sites{};
	if (!TETHER::ResolveAndValidateHooks(sites)) {
		logger::critical("TETHER refused to load: hook validation failed"sv);
		return false;
	}
	SKSE::AllocTrampoline(1 << 10);
	auto* messaging = SKSE::GetMessagingInterface();
	if (!messaging || !messaging->RegisterListener("SKSE", MessageHandler)) {
		logger::critical("TETHER: failed to register message listener"sv);
		return false;
	}
	logger::info("{} loaded"sv, Plugin::NAME);
	return true;
}
