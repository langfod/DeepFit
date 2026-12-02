#include <spdlog/sinks/basic_file_sink.h>

#include <memory>
#include <utility>

#include "Config.h"
#include "DeepFit.h"
#include "Menu.h"

namespace
{
	bool SetupLog()
	{
		auto dir = SKSE::log::log_directory();
		if (!dir)
			return false;
		auto path = *dir / "DeepFit.log";
		auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path.string(), true);
		auto log = std::make_shared<spdlog::logger>("global", std::move(sink));
		log->set_level(spdlog::level::trace);
		log->flush_on(spdlog::level::debug);
		spdlog::set_default_logger(std::move(log));
		// pattern: [2024-01-01 12:00:00.000] [threadid#] [log_level] [sourcefile.cpp:123] Log message
    	spdlog::set_pattern("[%Y-%m-%d %T.%e] [%t] [%l] [%s:%#] %v");
		return true;
	}

	void MessageHandler(SKSE::MessagingInterface::Message* a_msg)
	{
		if (!a_msg)
			return;
		if (a_msg->type == SKSE::MessagingInterface::kPostPostLoad)
			DeepFit::Menu::Register();
		if (a_msg->type == SKSE::MessagingInterface::kInputLoaded)
			DeepFit::Install();
		if (a_msg->type == SKSE::MessagingInterface::kPreLoadGame)
			DeepFit::OnGameLoad(true);   // 0.6.9c
		if (a_msg->type == SKSE::MessagingInterface::kPostLoadGame || a_msg->type == SKSE::MessagingInterface::kNewGame)
			DeepFit::OnGameLoad(false);
		if (a_msg->type == SKSE::MessagingInterface::kDataLoaded) {
			Config::get().load();
			DeepFit::LinkStaticBeards();   // 0.6.6
			DeepFit::Install();
			// (0.6.4: DeepFit's human mouth is no longer an extra part - it replaces the human mouth's own mesh)
		}
	}
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse, {.log = false});
	if (!SetupLog())
		return false;
	SPDLOG_INFO("{} {} Plugin Loaded", SKSE::GetPluginName(), SKSE::GetPluginVersion());
	SPDLOG_INFO(" Running on Skyrim v{}", REL::Module::get().version().string());
	
	Config::get().load();
	if (auto* msg = SKSE::GetMessagingInterface())
		msg->RegisterListener(MessageHandler);
	if (auto* pap = SKSE::GetPapyrusInterface())   // 0.6.9k: DeepFitNative.MawText (SkyrimNet)
		pap->Register(DeepFit::RegisterPapyrus);
	return true;
}
