#ifndef __RATUserAnalProc___
#define __RATUserAnalProc___

#include <RAT/DS/Run.hh>
#include <RAT/Processor.hh>
#include <TString.h>
#include <string>
#include <vector>
#include <random>
//#include <Rtypes.h>

class TFile;
class TTree;

namespace RAT {

class UserAnalProc : public Processor {
 public:
  UserAnalProc();
  virtual ~UserAnalProc();

  virtual Processor::Result DSEvent(DS::Root *ds) override;
  virtual void SetI(std::string param, int value) override;
  virtual void SetS(std::string param, std::string value) override;

  bool OpenFile(const std::string fileName);

 protected:
  std::string fileName_;
  TFile *outFile_;
  TTree *outTree_;
  int nPMT_;
  int verbosity_;

 protected:
 
  std::random_device rd;     // Random device
  std::mt19937 generator;    // Mersenne Twister generator
  std::uniform_int_distribution<unsigned int> distribution;
    
  unsigned int b_Run, b_Event, b_subEvent, b_fileIndex;
  unsigned int b_PMT_N;
  
  double b_NPE_opticalphoton;
  double b_NPE_PMTTurchN;
  double b_PMTTurchN_opticalphoton;
  
  double b_Absorption_opticalphoton;
  double b_StepTooSmall_opticalphoton;
  double b_NoRINDEX_opticalphoton;
  double b_FresnelRefraction_opticalphoton;
  double b_Other_opticalphoton;
  
  //std::vector<double> b_wavelength;
  
  std::vector<double> b_PMT_Q, b_PMT_T, b_PMT_KE, b_PMT_Q_Gd155, b_PMT_Q_Gd157 , b_PMT_Q_H, b_PMT_Q_gamma, b_PMT_Q_neutron, b_PMT_Q_Co60gamma_1_173, b_PMT_Q_Co60gamma_1_333;//[pC], [ns]
  std::vector<unsigned int> b_PMT_NPE_RENETESTDAQ, b_PMT_NPE_RENETESTDAQ_Gd155,b_PMT_NPE_RENETESTDAQ_Gd157,b_PMT_NPE_RENETESTDAQ_H,b_PMT_NPE_RENETESTDAQ_gamma,b_PMT_NPE_RENETESTDAQ_neutron,b_PMT_NPE_RENETESTDAQ_Co60gamma_1_173,b_PMT_NPE_RENETESTDAQ_Co60gamma_1_333;
  std::vector<double> b_PMT_DigiQ, b_PMT_DigiT;  // [pC],[ns]
  std::vector<double> b_PMT_NPE;                 // # of Photoelectron

  double b_MC_Edeposit, b_MC_Equench;                // [MeV]
  double b_MC_Nscint, b_MC_Nreemit, b_MC_Ncerenkov;  // # of photon

  double b_Gen_X, b_Gen_Y, b_Gen_Z, b_Gen_T, b_Gen_LastX, b_Gen_LastY, b_Gen_LastZ;      // [mm],[mm],[mm],[ns]
  double b_Gen_Px, b_Gen_Py, b_Gen_Pz, b_Gen_KE, b_Gen_LastKE;  // [MeV/C],[MeV/C],[MeV/C],[MeV]
  int b_Gen_PdgId;
  
  std::vector<std::string> b_GammaOriginName;
std::vector<double>      b_GammaOriginKE;
   

 protected:
  // For the neutron capture analysis... to be moved in a separate sub-class
  std::vector<double> b_Ncap_GammaKE;         // [MeV]
  double b_Ncap_SumGammaKE, b_Ncap_Edeposit;  // [MeV]
  int b_Ncap_PdgId;
  char b_Ncap_pName[30];
  char b_Ncap_Volume[30];            // Volume where neutron captured , ex) "target_GdLS", "target_vessel"
  double b_Ncap_X, b_Ncap_Y, b_Ncap_Z;  // [mm],[mm],[mm]
  
  int n_neutrons;
  std::vector<double> captureTime_neutron, b_NeutronCaptureTime_nGd, b_NeutronCaptureTime_H;
  
  int b_ev_PMTID;
  std::vector<double> WaveV;
  
  std::vector<std::vector<double>> b_PMT_FrontEndTime; //260721 time save
  
  std::vector<std::vector<double>> b_PMT_HitTime; //260721 time save
  
  std::vector<double> b_dE;
  
  std::vector<double> b_dEdX;
  std::vector<int> b_nPh;
  std::vector<int> b_BackstepN;
  
  std::vector<int> StartPPDGV;
  std::vector<double> StartPKEV;
  
  
  std::vector<double> b_killOpticalPh_X;
  std::vector<double> b_killOpticalPh_Y;
  std::vector<double> b_killOpticalPh_Z;
 
    
  double b_betaKE;
  double b_triggerTime;
  
  bool saveWaveform_;
  
  //ClassDef(UserAnalProc, 1)
};

}  // namespace RAT

#endif
