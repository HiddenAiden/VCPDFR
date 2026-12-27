#include "core/framework.h"

#include <utility>

namespace vcpdfr {

bool Framework::GoOnDuty() {
    if (duty_state_ != DutyState::OffDuty) {
        return false;
    }

    duty_state_ = DutyState::OnDuty;
    ClearCallout();
    return true;
}

bool Framework::GoOffDuty() {
    if (duty_state_ == DutyState::OffDuty) {
        return false;
    }

    duty_state_ = DutyState::OffDuty;
    ClearCallout();
    return true;
}

bool Framework::OfferCallout(int id, std::string title, Position position) {
    if (duty_state_ != DutyState::OnDuty || HasPendingCallout() || id <= 0 || title.empty()) {
        return false;
    }

    callout_id_ = id;
    callout_title_ = std::move(title);
    callout_position_ = position;
    callout_state_ = CalloutState::Offered;
    return true;
}

bool Framework::AcceptCallout() {
    if (callout_state_ != CalloutState::Offered) {
        return false;
    }

    callout_state_ = CalloutState::Active;
    return true;
}

bool Framework::CompleteCallout() {
    if (callout_state_ != CalloutState::Active) {
        return false;
    }

    callout_state_ = CalloutState::Completed;
    return true;
}

DutyState Framework::GetDutyState() const {
    return duty_state_;
}

CalloutState Framework::GetCalloutState() const {
    return callout_state_;
}

const std::string& Framework::GetCalloutTitle() const {
    return callout_title_;
}

Position Framework::GetCalloutPosition() const {
    return callout_position_;
}

bool Framework::HasPendingCallout() const {
    return callout_state_ == CalloutState::Offered || callout_state_ == CalloutState::Active;
}

void Framework::ClearCallout() {
    callout_state_ = CalloutState::None;
    callout_id_ = 0;
    callout_title_.clear();
    callout_position_ = Position{0.0F, 0.0F, 0.0F};
}

}  // namespace vcpdfr
