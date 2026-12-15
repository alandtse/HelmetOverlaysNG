// SPDX-License-Identifier: GPL-3.0-or-later WITH LicenseRef-Modding-Exception
// Copyright (c) 2026 HelmetOverlaysNG contributors. See COPYING and EXCEPTIONS.md.

#include "OriginalScanPlan.h"

#include <catch2/catch_test_macros.hpp>

using namespace std::chrono_literals;
using HONG::OriginalMod::PlanScan;
using HONG::OriginalMod::ScanKind;

TEST_CASE("frames inside the tick interval do no work unless forced", "[originalscan]")
{
	REQUIRE(PlanScan(100ms, 10s, false, false, true) == ScanKind::kNone);
	REQUIRE(PlanScan(100ms, 10s, true, false, true) == ScanKind::kFull);
}

TEST_CASE("known holders are verified each tick and fully re-walked rarely", "[originalscan]")
{
	REQUIRE(PlanScan(250ms, 1s, false, false, true) == ScanKind::kVerify);
	REQUIRE(PlanScan(250ms, 5s, false, false, true) == ScanKind::kFull);
}

TEST_CASE("with nothing found the full walk is slow", "[originalscan]")
{
	REQUIRE(PlanScan(250ms, 1s, false, false, false) == ScanKind::kNone);
	REQUIRE(PlanScan(250ms, 2s, false, false, false) == ScanKind::kFull);
}

TEST_CASE("while discovering, every tick is a full walk", "[originalscan]")
{
	REQUIRE(PlanScan(250ms, 250ms, false, true, false) == ScanKind::kFull);
	REQUIRE(PlanScan(250ms, 250ms, false, true, true) == ScanKind::kFull);
	REQUIRE(PlanScan(200ms, 10s, false, true, false) == ScanKind::kNone);
}
