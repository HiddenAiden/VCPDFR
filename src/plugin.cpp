#include "natives.h"  // Includes main.h, types.h and nativecaller.h.

#include "core/framework.h"

#include <cstdio>

namespace {

HMODULE g_module = nullptr;
vcpdfr::Framework g_framework;
int g_next_callout_id = 1;
int g_ticks_until_dispatch = 0;
constexpr int kFirstDispatchDelayTicks = 600;
constexpr int kNextDispatchDelayTicks = 1800;

void GoOnDuty(int, int, int, void*) {
    if (!g_framework.GoOnDuty()) {
        showNotification("VCPDFR: you are already on duty.");
        return;
    }

    g_ticks_until_dispatch = kFirstDispatchDelayTicks;
    showNotification("VCPDFR: on duty. Patrol Leonida and await dispatch.");
}

void GoOffDuty(int, int, int, void*) {
    if (!g_framework.GoOffDuty()) {
        showNotification("VCPDFR: you are already off duty.");
        return;
    }

    showNotification("VCPDFR: off duty.");
}

void AcceptCallout(int, int, int, void*) {
    if (!g_framework.AcceptCallout()) {
        showNotification("VCPDFR: no callout is waiting for acceptance.");
        return;
    }

    showNotification("VCPDFR: callout accepted. Drive to the marked area.");
}

void CompleteCallout(int, int, int, void*) {
    if (!g_framework.CompleteCallout()) {
        showNotification("VCPDFR: accept a callout before completing it.");
        return;
    }

    g_ticks_until_dispatch = kNextDispatchDelayTicks;
    showNotification("VCPDFR: callout completed.");
}

void OfferDispatchCallout() {
    const Ped player = PLAYER::PLAYER_PED_ID();
    const Vector3 player_position = ENTITY::GET_ENTITY_COORDS(player, FALSE);
    const vcpdfr::Position position{
        player_position.x + 25.0F,
        player_position.y + 25.0F,
        player_position.z,
    };

    // Placeholder location and scenario: real Leonida locations and entity
    // interactions will be added only after their natives are verified in game.
    if (g_framework.OfferCallout(g_next_callout_id, "Disturbance - prototype location", position)) {
        ++g_next_callout_id;
        showNotification("Dispatch: disturbance reported. Open VCPDFR in ViceMenu to respond.");
    }
}

void AddAction(int page, const char* label, void (*callback)(int, int, int, void*)) {
    VhMenuItem item{sizeof(VhMenuItem)};
    item.kind = VH_ITEM_ACTION;
    item.label = label;
    item.callback = callback;
    menuItemAdd(page, &item);
}

void ScriptMain() {
    const int page = menuPageAdd(g_module, "VCPDFR");
    AddAction(page, "Go on duty", GoOnDuty);
    AddAction(page, "Go off duty", GoOffDuty);
    AddAction(page, "Accept callout", AcceptCallout);
    AddAction(page, "Complete callout", CompleteCallout);

    for (;;) {
        if (g_framework.GetDutyState() == vcpdfr::DutyState::OnDuty) {
            if (g_framework.HasPendingCallout()) {
                char text[256];
                std::snprintf(text, sizeof(text), "VCPDFR | %s", g_framework.GetCalloutTitle().c_str());
                drawText(text, 0.50F, 0.014F, 0.018F, 0xFFFFFFFF, 1);
            } else if (--g_ticks_until_dispatch <= 0) {
                OfferDispatchCallout();
                g_ticks_until_dispatch = kNextDispatchDelayTicks;
            }
        }

        WAIT(0);
    }
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        scriptRegister(module, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(module);
    }
    return TRUE;
}
