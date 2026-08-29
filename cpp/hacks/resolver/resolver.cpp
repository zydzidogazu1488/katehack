#include "resolver.h"
#include "../../../inc.hpp"

void CResolver::Run(CBasePlayer* player, LagRecord* record, std::deque<LagRecord>& records) {
    if (!player || !player->IsAlive() || records.size() < 2) {
        return;
    }

    float speed = player->GetVelocity().Length2D();
    bool on_ground = (player->GetFlags() & FL_ONGROUND);

    if (!on_ground) {
        ResolveAir(player, record);
    }
    else if (speed > 0.1f) {
        ResolveWalk(player, record);
    }
    else {
        ResolveStand(player, record, records);
    }
}

void CResolver::ResolveStand(CBasePlayer* player, LagRecord* record, std::deque<LagRecord>& records) {
    if (!player) return;

    auto data = &player_resolver_data[player->EntIndex()];
    float lby = player->GetLowerBodyYawTarget();

    if (record->sim_time >= data->next_lby_update) {
        record->resolved_yaw = lby;
        data->next_lby_update = record->sim_time + 1.1f;
        return;
    }

    float freestanding_angle = CalculateFreestanding(player, record);
    if (freestanding_angle != 0.f) {
        record->resolved_yaw = freestanding_angle;
        return;
    }

    int missed_shots = data->missed_shots;
    float max_desync = player->GetMaxDesyncDelta();

    switch (missed_shots % 3) {
    case 0:
        record->resolved_yaw = player->GetEyeAngles().y + (data->last_side * max_desync);
        break;
    case 1:
        record->resolved_yaw = player->GetEyeAngles().y - (data->last_side * max_desync);
        break;
    case 2:
        record->resolved_yaw = data->last_moving_lby;
        break;
    }
}

float CResolver::CalculateFreestanding(CBasePlayer* player, LagRecord* record) {
    if (!player) return 0.f;
    return 0.f;
}