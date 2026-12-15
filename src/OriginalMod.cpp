// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#include "OriginalMod.h"

#include "OriginalScanPlan.h"
#include "OriginalWidgetUrl.h"

namespace HONG::OriginalMod
{
	namespace
	{
		constexpr std::array kPluginNames{ "ScribeOverlays.esp"sv, "HelmetView.esp"sv };
		constexpr int kSlots = 128;
		constexpr double kHiddenAlpha = 0.0;
		constexpr double kShownAlpha = 100.0;

		std::atomic_bool g_rescan{ false };

		struct Holder
		{
			std::string path;  // e.g. "_root.WidgetContainer.3"
			std::string_view movie;
		};

		bool StillLoaded(RE::GFxMovieView& a_hud, const Holder& a_holder)
		{
			RE::GFxValue url;
			return a_hud.GetVariable(&url, (a_holder.path + "._url").c_str()) && url.IsString() &&
			       IsMovie(url.GetString(), a_holder.movie);
		}

		// Hide by holder _alpha only: scripts and HUD modes rewrite the content and _visible.
		void SetAlpha(RE::GFxMovieView& a_hud, const Holder& a_holder, double a_alpha)
		{
			a_hud.SetVariableDouble((a_holder.path + "._alpha").c_str(), a_alpha, RE::GFxMovie::SetVarType::kNormal);
		}

		void Release(RE::GFxMovieView& a_hud, const Holder& a_holder)
		{
			SetAlpha(a_hud, a_holder, kShownAlpha);
		}

		std::vector<Holder> FindHolders(RE::GFxMovieView& a_hud)
		{
			std::vector<Holder> found;
			for (const auto& [container, movie] : kOverlaySlots) {
				RE::GFxValue value;
				if (!a_hud.GetVariable(&value, container) || !value.IsObject()) {
					continue;
				}
				for (int slot = 0; slot < kSlots; ++slot) {
					Holder holder{ std::format("{}.{}", container, slot), movie };
					if (StillLoaded(a_hud, holder)) {
						found.push_back(std::move(holder));
					}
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

	void Rescan()
	{
		g_rescan.store(true);
	}

	void Update(RE::GFxMovieView* a_hud, bool a_suppress)
	{
		using Clock = std::chrono::steady_clock;
		static RE::GFxMovieView* hud = nullptr;
		static std::vector<Holder> holders;
		static Clock::time_point lastTick, lastFull, discoverUntil;
		static bool logged = false;
		static bool suppressing = false;

		static const bool installed = IsInstalled();
		if (!installed || !a_hud) {
			return;
		}

		if (!a_suppress) {
			suppressing = false;
			if (!holders.empty()) {
				for (const auto& holder : holders) {
					Release(*a_hud, holder);
				}
				holders.clear();
			}
			return;
		}

		const auto now = Clock::now();
		bool force = g_rescan.exchange(false) || !suppressing;
		suppressing = true;
		if (a_hud != hud) {
			hud = a_hud;
			holders.clear();
			force = true;
		}
		if (force) {
			discoverUntil = now + kDiscoveryWindow;
		}

		const auto ms = [](Clock::duration a_d) { return std::chrono::duration_cast<std::chrono::milliseconds>(a_d); };
		const auto plan = PlanScan(ms(now - lastTick), ms(now - lastFull), force, now < discoverUntil, !holders.empty());
		if (plan == ScanKind::kNone) {
			return;
		}
		lastTick = now;

		if (plan == ScanKind::kFull) {
			lastFull = now;
			auto found = FindHolders(*a_hud);
			for (const auto& holder : holders) {
				if (std::ranges::none_of(found, [&](const Holder& a_found) { return a_found.path == holder.path; })) {
					Release(*a_hud, holder);
				}
			}
			holders = std::move(found);
		} else {
			std::erase_if(holders, [&](const Holder& a_holder) {
				if (StillLoaded(*a_hud, a_holder)) {
					return false;
				}
				Release(*a_hud, a_holder);
				return true;
			});
		}
		for (const auto& holder : holders) {
			SetAlpha(*a_hud, holder, kHiddenAlpha);
		}
		if (!holders.empty() && !logged) {
			logged = true;
			logger::info("Hid the original Helmet Overlays widget.");
		}
	}
}
