// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#pragma once

#include "TextMatch.h"

#include <array>
#include <string_view>

namespace HONG::OriginalMod
{
	// A place the HUD movie holds overlay clips in numbered slots, and the movie the original mod loads there.
	struct OverlaySlots
	{
		const char* container;
		std::string_view movie;
	};

	// SkyUI's widget loader (current release, ScribeOverlays.esp) and the older build's view loader
	// (HelmetView.esp).
	inline constexpr std::array<OverlaySlots, 2> kOverlaySlots{ {
		{ "_root.WidgetContainer", "overlaywidget.swf" },
		{ "_root.ViewLoader.Instance.ViewContainer", "helmetview.swf" },
	} };

	// True when the file named by a_url (a Flash clip's _url) is a_movie.
	inline bool IsMovie(std::string_view a_url, std::string_view a_movie)
	{
		const auto slash = a_url.find_last_of("/\\");
		const auto file = slash == std::string_view::npos ? a_url : a_url.substr(slash + 1);
		return file.size() == a_movie.size() && ContainsNoCase(file, a_movie);
	}
}
