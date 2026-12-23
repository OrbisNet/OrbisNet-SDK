# Peer-to-peer networking {#peer_networking}

Some games send plain UDP packets straight to other players' IP addresses. OrbisNet can carry that traffic between consoles, so players don't need to open ports.

You need three things:

1. The UDP port the game uses
2. A **peer group** with the players who should reach each other
3. Virtual addresses in place of the real IP addresses

## 1. Register the game's port

Do this in `Start()`, before the game opens its sockets:

```cpp
static constexpr uint16_t GamePort = 3659;

void RegisterGamePort()
{
    OrbisNetAddPeerPort(GamePort);
}
```

## 2. Join a peer group

Players who join a group with the same key can reach each other. Use something unique to the match, such as your server's match ID:

```cpp
void OnMatchFound(const char* MatchKey)
{
    if (!OrbisNetPeerGroupJoin(MatchKey, 8))
    {
        OrbisNet::LogError("Could not start joining %s", MatchKey);
    }
}

void OnMatchEnded(const char* MatchKey)
{
    OrbisNetPeerGroupLeave(MatchKey);
}
```

@note `true` means the request was sent, not that you are in the group yet. Joining finishes in the background, and the OrbisNet log shows the result.

Add your game's name to the key, so it can't collide with another game's.

## 3. Use virtual addresses

Each OrbisNet account has a virtual IPv4 address in the range `100.64.0.0/10`. Give the game this address wherever it expects another player's IP:

```cpp
void LogPeerAddress(uint64_t AccountId)
{
    const uint32_t Address = OrbisNetPeerAddressForAccount(AccountId);
    OrbisNet::LogInfo("%u.%u.%u.%u", Address >> 24, (Address >> 16) & 0xFF, (Address >> 8) & 0xFF, Address & 0xFF);
}
```

The address is in **host byte order**. Convert it with `sceNetHtonl()` before you put it in a socket address.
