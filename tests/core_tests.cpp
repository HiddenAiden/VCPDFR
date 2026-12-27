#include "core/framework.h"

#include <cassert>
#include <iostream>

namespace {

void DutyRequiresValidTransitions() {
    vcpdfr::Framework framework;
    assert(framework.GetDutyState() == vcpdfr::DutyState::OffDuty);
    assert(!framework.GoOffDuty());
    assert(framework.GoOnDuty());
    assert(!framework.GoOnDuty());
    assert(framework.GoOffDuty());
}

void CalloutRequiresDutyAndOrderedResponses() {
    vcpdfr::Framework framework;
    const vcpdfr::Position position{10.0F, 20.0F, 30.0F};

    assert(!framework.OfferCallout(1, "Test", position));
    assert(framework.GoOnDuty());
    assert(framework.OfferCallout(1, "Test", position));
    assert(!framework.OfferCallout(2, "Duplicate", position));
    assert(!framework.CompleteCallout());
    assert(framework.AcceptCallout());
    assert(!framework.AcceptCallout());
    assert(framework.GetCalloutState() == vcpdfr::CalloutState::Active);
    assert(framework.CompleteCallout());
    assert(framework.GetCalloutState() == vcpdfr::CalloutState::Completed);
    assert(!framework.HasPendingCallout());
}

void EndingDutyClearsPendingCallout() {
    vcpdfr::Framework framework;
    assert(framework.GoOnDuty());
    assert(framework.OfferCallout(7, "Test", vcpdfr::Position{1.0F, 2.0F, 3.0F}));
    assert(framework.AcceptCallout());
    assert(framework.GoOffDuty());
    assert(framework.GetCalloutState() == vcpdfr::CalloutState::None);
    assert(!framework.HasPendingCallout());
}

void InvalidCalloutsAreRejected() {
    vcpdfr::Framework framework;
    assert(framework.GoOnDuty());
    assert(!framework.OfferCallout(0, "Test", vcpdfr::Position{}));
    assert(!framework.OfferCallout(1, "", vcpdfr::Position{}));
}

}  // namespace

int main() {
    DutyRequiresValidTransitions();
    CalloutRequiresDutyAndOrderedResponses();
    EndingDutyClearsPendingCallout();
    InvalidCalloutsAreRejected();
    std::cout << "All VCPDFR core tests passed.\n";
    return 0;
}
