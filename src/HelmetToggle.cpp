// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#include "HelmetToggle.h"

namespace HONG::HelmetToggle
{
	namespace
	{
		constexpr auto kPluginName = "Helmet Toggle 2.esp"sv;
		constexpr RE::FormID kHelmetStateId = 0x804;  // HT_HelmetState (TESGlobal)

		RE::TESGlobal* g_helmetState = nullptr;
	}

	void Init()
	{
		g_helmetState = nullptr;
		const auto handler = RE::TESDataHandler::GetSingleton();
		if (!handler || !handler->LookupLoadedModByName(kPluginName)) {
			return;
		}
		g_helmetState = handler->LookupForm<RE::TESGlobal>(kHelmetStateId, kPluginName);
		if (g_helmetState) {
			logger::info("{} detected; HT_HelmetState global resolved.", kPluginName);
		} else {
			logger::warn("{} detected, but HT_HelmetState ({:08X}) was not found.", kPluginName, kHelmetStateId);
		}
	}

	bool IsHidden()
	{
		return g_helmetState && g_helmetState->value > 0.0f;
	}
}
