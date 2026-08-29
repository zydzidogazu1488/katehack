#pragma once
#include <deque>
struct PlayerResolverData {
    float next_lby_update;
    int missed_shots;
    int last_side;
    float last_moving_lby;
};

class CResolver {
public:
    void Run(CBasePlayer* player, LagRecord* record, std::deque<LagRecord>& records);
    void ResolveStand(CBasePlayer* player, LagRecord* record, std::deque<LagRecord>& records);
    void ResolveAir(CBasePlayer* player, LagRecord* record) {}
    void ResolveWalk(CBasePlayer* player, LagRecord* record) {}
    float CalculateFreestanding(CBasePlayer* player, LagRecord* record);
};

inline PlayerResolverData player_resolver_data[64];

