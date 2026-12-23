/**
 * @file
 * @brief Carries a game's UDP traffic between players.
 */
#pragma once
#include <cstdint>

#include "OrbisNetSdk/Api.h"

/**
 * @defgroup peer Peer networking
 * @brief Carries a game's UDP traffic between players.
 *
 * See @ref peer_networking for how the parts fit together.
 * @{
 */

/**
 * @brief Starts joining a peer group. The group is created if it doesn't exist.
 * @param Key The group's name. Everyone with the same key ends up in the same group.
 * @param MaxSlots The most players the group can have. `0` means 16.
 * @return `true` if the request was started or you already joined. `false` if the key is empty or no more groups can be joined.
 * @note Joining finishes in the background. Check the OrbisNet log for the result.
 */
ORBISNET_API bool OrbisNetPeerGroupJoin(const char* Key, uint16_t MaxSlots);

/**
 * @brief Leaves a peer group.
 * @param Key The group's name. Unknown names are ignored. If joining hasn't finished yet, you leave as soon as it has.
 */
ORBISNET_API void OrbisNetPeerGroupLeave(const char* Key);

/**
 * @brief Tells OrbisNet to carry the game's UDP traffic on a port.
 *
 * Call it before the game opens its sockets.
 * @param Port The port in host byte order. `0` and `3658` are ignored, because OrbisNet already handles 3658.
 */
ORBISNET_API void OrbisNetAddPeerPort(uint16_t Port);

/**
 * @brief Returns the virtual IPv4 address of a player.
 * @param AccountId The player's OrbisNet account ID.
 * @return An address in `100.64.0.0/10` in host byte order, or `0` if @p AccountId is `0`.
 */
ORBISNET_API uint32_t OrbisNetPeerAddressForAccount(uint64_t AccountId);

/** @} */
