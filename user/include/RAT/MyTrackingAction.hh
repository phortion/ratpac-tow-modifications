#ifndef MY_TRACKING_ACTION_HH
#define MY_TRACKING_ACTION_HH

#include "G4UserTrackingAction.hh"
#include "G4Track.hh"

class MyTrackingAction : public G4UserTrackingAction {
public:
  virtual void PreUserTrackingAction(const G4Track* track) override;
};

#endif

