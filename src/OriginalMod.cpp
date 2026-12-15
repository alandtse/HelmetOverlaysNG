// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#include "OriginalMod.h"

#include "OriginalWidgetUrl.h"

namespace HONG::OriginalMod
{
	namespace
	{
		constexpr std::array kPluginNames{ "ScribeOverlays.esp"sv, "HelmetView.esp"sv };
		constexpr int kSlots = 128;
		constexpr auto kScanInterval = std::chrono::milliseconds(250);
		constexpr double kHiddenAlpha = 0.0;
		constexpr double kShownAlpha = 100.0;

		// Hide by holder _alpha only: scripts and HUD modes rewrite the content and _visible.
		int SetOverlayAlpha(RE::GFxMovieView& a_hud, double a_alpha)
		{
			int found = 0;
			for (const auto& [container, movie] : kOverlaySlots) {
				RE::GFxValue value;
				if (!a_hud.GetVariable(&value, container) || !value.IsObject()) {
					continue;
				}
				for (int slot = 0; slot < kSlots; ++slot) {
					const auto holder = std::format("{}.{}", container, slot);
					if (!a_hud.GetVariable(&value, (holder + "._url").c_str()) || !value.IsString() ||
						!IsMovie(value.GetString(), movie)) {
						continue;
					}
					a_hud.SetVariableDouble((holder + "._alpha").c_str(), a_alpha, RE::GFxMovie::SetVarType::kNormal);
					++found;
				}
			}
			return found;
		}
	}

	bool IsInstalled()
	{
		const auto handler = RE::TESDataHandler::GetSingleton();
		return handler && std::ranges::any_of(kPluginNames, [handler](std::string_view a_name) {
			return handler->LookupLoadedModByName(a_name) || handler->LookupLoadedLightModByName(a_name);
		});
	}

	void Update(RE::GFxMovieView* a_hud, bool a_suppress)
	{
		static std::chrono::steady_clock::time_point lastScan;
		static bool hidden = false;
		static bool logged = false;

		static const bool installed = IsInstalled();
		if (!installed || !a_hud || (!a_suppress && !hidden)) {
			return;
		}
		const auto now = std::chrono::steady_clock::now();
		if (now - lastScan < kScanInterval) {
			return;
		}
		lastScan = now;

		if (!a_suppress) {
			SetOverlayAlpha(*a_hud, kShownAlpha);
			hidden = false;
		} else if (SetOverlayAlpha(*a_hud, kHiddenAlpha) > 0) {
			hidden = true;
			if (!logged) {
				logged = true;
				logger::info("Hid the original Helmet Overlays widget.");
			}
		}
	}
}
