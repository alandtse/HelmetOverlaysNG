// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#pragma once

namespace HONG::OriginalMod
{
	// True when a plugin of the original Helmet Overlays (either build) is in the load order.
	// Valid from kDataLoaded.
	bool IsInstalled();

	// Hides the original mod's overlay movie inside the HUD while a_suppress is set, and shows it
	// again when the setting is turned off. Its quests and scripts keep running, so nothing is
	// written to the save. Call from the HUD's PostDisplay; scans are rate limited.
	void Update(RE::GFxMovieView* a_hud, bool a_suppress);

	// The original widget loads after a game load, with no event of its own: call on load/new game so the
	// next frames search every slot for it.
	void Rescan();
}
