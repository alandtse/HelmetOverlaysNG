// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#include "OriginalWidgetUrl.h"

#include <catch2/catch_test_macros.hpp>

using HONG::OriginalMod::IsMovie;
using HONG::OriginalMod::kOverlaySlots;

TEST_CASE("an overlay movie matches in any folder and case", "[originalmod]")
{
	REQUIRE(IsMovie("Data/Interface/exported/widgets/overlaywidget.swf", "overlaywidget.swf"));
	REQUIRE(IsMovie("exported\\widgets\\OverlayWidget.swf", "overlaywidget.swf"));
	REQUIRE(IsMovie("overlays/HelmetView.swf", "helmetview.swf"));
	REQUIRE(IsMovie("helmetview.swf", "helmetview.swf"));
}

TEST_CASE("other movies are left alone", "[originalmod]")
{
	REQUIRE_FALSE(IsMovie("", "overlaywidget.swf"));
	REQUIRE_FALSE(IsMovie("overlays/MagicView.swf", "helmetview.swf"));
	REQUIRE_FALSE(IsMovie("widgets/myoverlaywidget.swf", "overlaywidget.swf"));
	REQUIRE_FALSE(IsMovie("overlaywidget.swf/other.swf", "overlaywidget.swf"));
}

TEST_CASE("each build's container is paired with its own movie", "[originalmod]")
{
	REQUIRE(kOverlaySlots[0].movie == "overlaywidget.swf");
	REQUIRE(kOverlaySlots[1].movie == "helmetview.swf");
}
