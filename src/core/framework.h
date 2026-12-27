#pragma once

#include <string>

namespace vcpdfr {

struct Position {
    float x;
    float y;
    float z;
};

enum class DutyState {
    OffDuty,
    OnDuty,
};

enum class CalloutState {
    None,
    Offered,
    Active,
    Completed,
};

// Game-independent state transitions. The in-game adapter must call these only
// from ViceHook's script thread or a menu callback.
class Framework {
public:
    bool GoOnDuty();
    bool GoOffDuty();

    bool OfferCallout(int id, std::string title, Position position);
    bool AcceptCallout();
    bool CompleteCallout();

    DutyState GetDutyState() const;
    CalloutState GetCalloutState() const;
    const std::string& GetCalloutTitle() const;
    Position GetCalloutPosition() const;
    bool HasPendingCallout() const;

private:
    void ClearCallout();

    DutyState duty_state_ = DutyState::OffDuty;
    CalloutState callout_state_ = CalloutState::None;
    int callout_id_ = 0;
    std::string callout_title_;
    Position callout_position_{0.0F, 0.0F, 0.0F};
};

}  // namespace vcpdfr
