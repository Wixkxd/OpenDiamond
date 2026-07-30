#pragma once

// OpenDiamond has one public feature set. There are no per-user editions,
// embedded license keys, or account-specific build flags.
#define OPEND_VER_STRING "v2.3.2"
#define OPEND_VER_WSTRING L"v2.3.2"
#define OPEND_VER_SHORT_STRING "v2.3"
#define OPEND_VER_SHORT_WSTRING L"v2.3"

#define OPEND_EDITION_FREE 0
#define OPEND_EDITION_BASIC 1
#define OPEND_EDITION_PREMIUM 2
#define OPEND_EDITION_PRO 3
#define OPEND_EDITION_SAAYA 10
#define OPEND_EDITION_DEV 255

// Use the complete local feature set without authentication or paid tiers.
#define OPEND_EDITION OPEND_EDITION_DEV

// These are local gameplay features, not external OpenDiamond services.
#define EH_ARROW_ENABLED
#define ANTI_COMMAND_ENABLED
#define FAST_NUKER_ENABLED
