#include "RAT/MyTrackingAction.hh"
#include "RAT/TrackStorage.hh"

void MyTrackingAction::PreUserTrackingAction(const G4Track* track) {
  // Only store charged particles
  if (track->GetParticleDefinition()->GetPDGCharge() != 0.0) {
  std::cout<<"CHECK"<<std::endl;
    globalTrackList.push_back(track);
  }
}

