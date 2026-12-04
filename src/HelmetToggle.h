// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#pragma once

namespace HONG::HelmetToggle
{
	// Looks up Helmet Toggle 2's HT_HelmetState global (no-op when Helmet Toggle 2.esp
	// is not in the load order). Valid from kDataLoaded.
	void Init();

	// True when Helmet Toggle 2.esp is loaded and currently hiding the player's headgear
	// or raising a visor (HT_HelmetState > 0).
	bool IsHidden();
}
