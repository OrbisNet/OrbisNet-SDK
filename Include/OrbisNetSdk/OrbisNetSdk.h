/**
 * @file
 * @brief Includes every SDK header that your toolchain supports.
 */
#pragma once
#include "OrbisNetSdk/Api.h"
#include "OrbisNetSdk/Log.h"
#include "OrbisNetSdk/Hooks.h"
#include "OrbisNetSdk/Http.h"
#include "OrbisNetSdk/Memory.h"
#include "OrbisNetSdk/PeerGroup.h"
#include "OrbisNetSdk/TitleService.h"

#if !defined(ORBISNET_OPENORBIS)
#include "OrbisNetSdk/WebSocket.h"
#include "OrbisNetSdk/PUIExt.h"
#endif

#if !defined(ORBISNET_SDK_IMPL)
#include "OrbisNetSdk/Extension.h"
#endif
