// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#pragma once

#include <chrono>

namespace HONG::OriginalMod
{
	enum class ScanKind
	{
		kNone,
		kVerify,  // re-check the holders already found
		kFull,    // walk every slot of every container
	};

	inline constexpr auto kTickInterval = std::chrono::milliseconds(250);
	inline constexpr auto kDiscoveryWindow = std::chrono::seconds(10);
	inline constexpr auto kFullIntervalIdle = std::chrono::seconds(2);
	inline constexpr auto kFullIntervalKnown = std::chrono::seconds(5);

	// Decides what a HUD frame does. a_force asks for a full walk now (the HUD movie changed or a game
	// load began); a_discovering keeps full walks at the tick rate while the original widget is expected to
	// load; a_haveHolders is whether any holder is already known.
	constexpr ScanKind PlanScan(std::chrono::milliseconds a_sinceTick, std::chrono::milliseconds a_sinceFull,
		bool a_force, bool a_discovering, bool a_haveHolders)
	{
		if (a_force) {
			return ScanKind::kFull;
		}
		if (a_sinceTick < kTickInterval) {
			return ScanKind::kNone;
		}
		const auto fullEvery = a_discovering ? std::chrono::milliseconds(kTickInterval) :
		                       a_haveHolders ? std::chrono::milliseconds(kFullIntervalKnown) :
		                                       std::chrono::milliseconds(kFullIntervalIdle);
		if (a_sinceFull >= fullEvery) {
			return ScanKind::kFull;
		}
		return a_haveHolders ? ScanKind::kVerify : ScanKind::kNone;
	}
}
