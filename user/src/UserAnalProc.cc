#include "RAT/UserAnalProc.hh"

#include <TFile.h>
#include <TTree.h>

#include <iostream>
#include <typeinfo>
#include <RAT/Gsim.hh>
#include <cstdint>  // Provides UINT32_MAX
//#include <Riostream.h>

using namespace std;

namespace RAT {

UserAnalProc::UserAnalProc() : Processor("Analntuple"),
    generator(static_cast<std::mt19937::result_type>(rd())),  // Seed the generator
    distribution(0, UINT32_MAX) {
  fileName_ = "ntuple.root";
  outFile_ = nullptr;
  outTree_ = nullptr;

  nPMT_ = 0;

  verbosity_ = 0;  
  
  saveWaveform_ = false;
}

UserAnalProc::~UserAnalProc() {
  if (!outFile_) return;

  outFile_->cd();
  outTree_->Write();
  outFile_->Close();
}

void UserAnalProc::SetS(std::string param, std::string value) {
  if (param == "file") {
    fileName_ = value;
  }
}

void UserAnalProc::SetI(std::string param, int value) {
  if (param == "nPMT") {
    b_PMT_N = nPMT_ = value;
  } else if (param == "verbosity") {
    verbosity_ = value;
  } else if (param == "saveWaveform") {
    saveWaveform_ = (value != 0);
  }
}

bool UserAnalProc::OpenFile(const std::string fileName) {
  outFile_ = TFile::Open(fileName.c_str(), "RECREATE");
  if (!outFile_ or !outFile_->IsOpen()) return false;
  outFile_->cd();

  // Data Tree
  outTree_ = new TTree("output", "output");

  outTree_->Branch("Run", &b_Run, "Run/i");
  outTree_->Branch("Event", &b_Event, "Event/i");
  outTree_->Branch("subEvent",&b_subEvent, "subEvent/i");
  outTree_->Branch("fileIndex", &b_fileIndex, "fileIndex/i");
  
// Generate a random number
    b_fileIndex = distribution(generator);

  b_PMT_NPE.resize(nPMT_);
  b_PMT_Q.resize(nPMT_);
  b_PMT_NPE_RENETESTDAQ.resize(nPMT_);
  b_PMT_KE.resize(nPMT_);
  b_PMT_T.resize(nPMT_);
  b_PMT_DigiQ.resize(nPMT_);
  b_PMT_DigiT.resize(nPMT_);
  
  b_PMT_FrontEndTime.resize(nPMT_);
  
  b_PMT_HitTime.resize(nPMT_);
  
  b_PMT_Q_Gd155.resize(nPMT_);
  b_PMT_Q_Gd157.resize(nPMT_);
  b_PMT_Q_H.resize(nPMT_);
  
  b_PMT_Q_gamma.resize(nPMT_);
  
  b_PMT_Q_neutron.resize(nPMT_);
  
  b_PMT_Q_Co60gamma_1_173.resize(nPMT_);
  b_PMT_Q_Co60gamma_1_333.resize(nPMT_);
  
  b_PMT_NPE_RENETESTDAQ_Gd155.resize(nPMT_);
  b_PMT_NPE_RENETESTDAQ_Gd157.resize(nPMT_);
  b_PMT_NPE_RENETESTDAQ_H.resize(nPMT_);
  
  b_PMT_NPE_RENETESTDAQ_gamma.resize(nPMT_);
  
  b_PMT_NPE_RENETESTDAQ_neutron.resize(nPMT_);
  
  b_PMT_NPE_RENETESTDAQ_Co60gamma_1_173.resize(nPMT_);
  b_PMT_NPE_RENETESTDAQ_Co60gamma_1_333.resize(nPMT_);
  
  outTree_->Branch("PMT_N", &b_PMT_N, "PMT_N/i");
  outTree_->Branch("PMT_NPE", &b_PMT_NPE[0], "PMT_NPE[PMT_N]/D");
  
  //outTree_->Branch("NPE_opticalphoton", &b_NPE_opticalphoton, "NPE_opticalphoton/D");
  
  //outTree_->Branch("NPE_PMTTurchN", &b_NPE_PMTTurchN, "NPE_PMTTurchN/D");
  
 // outTree_->Branch("PMTTurchN_opticalphoton", &b_PMTTurchN_opticalphoton, "PMTTurchN_opticalphoton/D");
  
  //outTree_->Branch("Absorption_opticalphoton", &b_Absorption_opticalphoton, "Absorption_opticalphoton/D");
  //outTree_->Branch("StepTooSmall_opticalphoton", &b_StepTooSmall_opticalphoton, "StepTooSmall_opticalphoton/D");
  //outTree_->Branch("NoRINDEX_opticalphoton", &b_NoRINDEX_opticalphoton, "NoRINDEX_opticalphoton/D");
  //outTree_->Branch("FresnelRefraction_opticalphoton", &b_FresnelRefraction_opticalphoton, "FresnelRefraction_opticalphoton/D");
  //outTree_->Branch("Other_opticalphoton", &b_Other_opticalphoton, "Other_opticalphoton/D");
  
  //outTree_->Branch("wavelength", &b_wavelength);
  
  outTree_->Branch("PMT_NPE_RENETESTDAQ", &b_PMT_NPE_RENETESTDAQ[0], "PMT_NPE_RENETESTDAQ[PMT_N]/I");
  
  outTree_->Branch("PMT_NPE_RENETESTDAQ_Gd155", &b_PMT_NPE_RENETESTDAQ_Gd155[0], "PMT_NPE_RENETESTDAQ_Gd155[PMT_N]/I");
  outTree_->Branch("PMT_NPE_RENETESTDAQ_Gd157", &b_PMT_NPE_RENETESTDAQ_Gd157[0], "PMT_NPE_RENETESTDAQ_Gd157[PMT_N]/I");
  outTree_->Branch("PMT_NPE_RENETESTDAQ_H", &b_PMT_NPE_RENETESTDAQ_H[0], "PMT_NPE_RENETESTDAQ_H[PMT_N]/I");
  outTree_->Branch("PMT_NPE_RENETESTDAQ_gamma", &b_PMT_NPE_RENETESTDAQ_gamma[0], "PMT_NPE_RENETESTDAQ_gamma[PMT_N]/I");
  outTree_->Branch("PMT_NPE_RENETESTDAQ_neutron", &b_PMT_NPE_RENETESTDAQ_neutron[0], "PMT_NPE_RENETESTDAQ_neutron[PMT_N]/I");
  outTree_->Branch("PMT_NPE_RENETESTDAQ_Co60gamma_1_173", &b_PMT_NPE_RENETESTDAQ_Co60gamma_1_173[0], "PMT_NPE_RENETESTDAQ_Co60gamma_1_173[PMT_N]/I");
  outTree_->Branch("PMT_NPE_RENETESTDAQ_Co60gamma_1_333", &b_PMT_NPE_RENETESTDAQ_Co60gamma_1_333[0], "PMT_NPE_RENETESTDAQ_Co60gamma_1_333[PMT_N]/I");
  
  
  outTree_->Branch("PMT_Q", &b_PMT_Q[0], "PMT_Q[PMT_N]/D");
  outTree_->Branch("PMT_T", &b_PMT_T[0], "PMT_T[PMT_N]/D");
  outTree_->Branch("PMT_DigiQ", &b_PMT_DigiQ[0], "PMT_DigiQ[PMT_N]/D");
  outTree_->Branch("PMT_DigiT", &b_PMT_DigiT[0], "PMT_DigiT[PMT_N]/D");
  outTree_->Branch("PMT_KE", &b_PMT_KE[0], "PMT_KE[PMT_N]/D");

  outTree_->Branch("MC_Edeposit", &b_MC_Edeposit, "MC_Edeposit/D");
  outTree_->Branch("MC_Equench", &b_MC_Equench, "MC_Equench/D");
  outTree_->Branch("MC_Nscint", &b_MC_Nscint, "MC_nscint/D");
  outTree_->Branch("MC_Neeemit", &b_MC_Nreemit, "MC_Nreemit/D");
  outTree_->Branch("MC_Ncerenkov", &b_MC_Ncerenkov, "MC_Ncerenkov/D");
  
  outTree_->Branch("Gen_X", &b_Gen_X, "Gen_X/D");
  outTree_->Branch("Gen_Y", &b_Gen_Y, "Gen_Y/D");
  outTree_->Branch("Gen_Z", &b_Gen_Z, "Gen_Z/D");
  outTree_->Branch("Gen_T", &b_Gen_T, "Gen_T/D");
  
  outTree_->Branch("Gen_LastX", &b_Gen_LastX, "Gen_LastX/D");
  outTree_->Branch("Gen_LastY", &b_Gen_LastY, "Gen_LastY/D");
  outTree_->Branch("Gen_LastZ", &b_Gen_LastZ, "Gen_LastZ/D");
   
  outTree_->Branch("Gen_Px", &b_Gen_Px, "Gen_Px/D");
  outTree_->Branch("Gen_Py", &b_Gen_Py, "Gen_Py/D");
  outTree_->Branch("Gen_Pz", &b_Gen_Pz, "Gen_Pz/D");
  outTree_->Branch("Gen_KE", &b_Gen_KE, "Gen_KE/D");
  
  outTree_->Branch("Gen_LastKE", &b_Gen_LastKE, "Gen_LastKE/D");

  outTree_->Branch("Gen_PdgId", &b_Gen_PdgId, "Gen_PdgId/I");

  // Variables for neutron capture analysis
  outTree_->Branch("Ncap_GammaKE", &b_Ncap_GammaKE);
  outTree_->Branch("Ncap_SumGammaKE", &b_Ncap_SumGammaKE, "Ncap_SumGammaKE/D");
  outTree_->Branch("Ncap_PdgId", &b_Ncap_PdgId, "Ncap_PdgId/I");
  outTree_->Branch("Ncap_pName", &b_Ncap_pName, "Ncap_pName/C");
  outTree_->Branch("Ncap_Edeposit", &b_Ncap_Edeposit, "Ncap_Edeposit/D");
  outTree_->Branch("Ncap_Volume", &b_Ncap_Volume, "Ncap_Volume/C");
  outTree_->Branch("Ncap_X", &b_Ncap_X, "Ncap_X/D");
  outTree_->Branch("Ncap_Y", &b_Ncap_Y, "Ncap_Y/D");
  outTree_->Branch("Ncap_Z", &b_Ncap_Z, "Ncap_Z/D");
  
  outTree_->Branch("NeutronCaptureTime_nGd", &b_NeutronCaptureTime_nGd);
  outTree_->Branch("NeutronCaptureTime_H", &b_NeutronCaptureTime_H);
  
  outTree_->Branch("n_neutrons", &n_neutrons, "n_neutrons/i");
  
  outTree_->Branch("betaKE", &b_betaKE, "betaKE/D");
   
  outTree_->Branch("triggerTime", &b_triggerTime, "triggerTime/D");
  
  outTree_->Branch("PMT_Q_Gd155", &b_PMT_Q_Gd155[0], "PMT_Q_Gd155[PMT_N]/D");
  outTree_->Branch("PMT_Q_Gd157", &b_PMT_Q_Gd157[0], "PMT_Q_Gd157[PMT_N]/D");
  
  outTree_->Branch("PMT_Q_H", &b_PMT_Q_H[0], "PMT_Q_H[PMT_N]/D");
  
  outTree_->Branch("PMT_Q_gamma", &b_PMT_Q_gamma[0], "PMT_Q_gamma[PMT_N]/D");
  
  outTree_->Branch("PMT_Q_neutron", &b_PMT_Q_neutron[0], "PMT_Q_neutron[PMT_N]/D");
  
  outTree_->Branch("PMT_Q_Co60gamma_1_173", &b_PMT_Q_Co60gamma_1_173[0], "PMT_Q_Co60gamma_1_173[PMT_N]/D");
  outTree_->Branch("PMT_Q_Co60gamma_1_333", &b_PMT_Q_Co60gamma_1_333[0], "PMT_Q_Co60gamma_1_333[PMT_N]/D");
  
 outTree_->Branch("Tev_PMTID", &b_ev_PMTID, "Tev_PMTID/I");
 outTree_->Branch("TPMT_WaveV", &WaveV);
 
 outTree_->Branch("PMT_FrontEndTime", &b_PMT_FrontEndTime);
 
 //outTree_->Branch("PMT_HitTime", &b_PMT_HitTime);
 
 outTree_->Branch("killOpticalPh_X", &b_killOpticalPh_X);
 outTree_->Branch("killOpticalPh_Y", &b_killOpticalPh_Y);
 outTree_->Branch("killOpticalPh_Z", &b_killOpticalPh_Z);
 
 //outTree_->Branch("MC_dEdX", &b_dEdX);
 //outTree_->Branch("MC_dE", &b_dE);
 //outTree_->Branch("MC_nPh", &b_nPh);
 //outTree_->Branch("MC_BackstepN", &b_BackstepN);
 
 outTree_->Branch("TStartPPDGID", &StartPPDGV);
 outTree_->Branch("TStartPKEV", &StartPKEV);
 
 outTree_->Branch("GammaOriginName", &b_GammaOriginName);
outTree_->Branch("GammaOriginKE",   &b_GammaOriginKE);
     
  return true;
}

Processor::Result UserAnalProc::DSEvent(DS::Root *ds) {
  if (!outFile_) {
    if (!OpenFile(fileName_)) return Processor::FAIL;
  }

  DS::MC *mcEvent = ds->GetMC();
if (!mcEvent) return Processor::FAIL;

// Simple internal switch
//const bool saveAlways = true;   // true: save even when EVCount==0
                                // false: save only when EV exists
                                
const bool saveAlways = false;   // true: save even when EVCount==0
                                // false: save only when EV exists

int NSubEv = ds->GetEVCount();
cout << "EVCount " << NSubEv << endl;

if (NSubEv <= 0) {
  if (!saveAlways) {
    cerr << "Check Threshold!" << endl;
    return Processor::OK;
  }
  NSubEv = 1;      // force one fill for MC-only saving
}

  for (int subev = 0; subev < NSubEv; ++subev) {
  b_subEvent = (ds->GetEVCount() > 0) ? subev : -1;
  b_Run = ds->GetRunID();
  b_Event = mcEvent->GetID();
cout<<"b_Run "<<b_Run<<endl;
cout<<"b_Event "<<b_Event<<"--------------------------------------"<<endl;
cout<<"subev "<<subev<<" -------"<<endl;
  const int nPMT = mcEvent->GetMCPMTCount();
  if (!saveAlways) {
  if (nPMT > nPMT_ || nPMT<=0) {
    if (verbosity_ > 0) cerr << "nPMT in mcEvent > nPMT in the setup!!!" << endl;
    return Processor::ABORT;
  }
  }
  
  for (int i = 0; i < nPMT_; ++i) {
    b_PMT_Q[i] = b_PMT_T[i] = b_PMT_NPE[i] = b_PMT_KE[i] = b_PMT_Q_Gd155[i] = b_PMT_Q_Gd157[i] = b_PMT_Q_H[i] = b_PMT_Q_gamma[i] = b_PMT_Q_neutron[i]= b_PMT_Q_Co60gamma_1_173[i] = b_PMT_Q_Co60gamma_1_333[i] = 0;
    b_PMT_NPE_RENETESTDAQ[i] = b_PMT_NPE_RENETESTDAQ_Gd155[i] = b_PMT_NPE_RENETESTDAQ_Gd157[i] = b_PMT_NPE_RENETESTDAQ_H[i] = b_PMT_NPE_RENETESTDAQ_gamma[i] = b_PMT_NPE_RENETESTDAQ_neutron[i] = b_PMT_NPE_RENETESTDAQ_Co60gamma_1_173[i] = b_PMT_NPE_RENETESTDAQ_Co60gamma_1_333[i] = 0;
    b_PMT_DigiQ[i] = b_PMT_DigiT[i] = 0;
    
    b_PMT_FrontEndTime[i].clear();
    
    b_PMT_HitTime[i].clear();
    
  }
  StartPPDGV.clear();
  StartPKEV.clear();
  
  
  b_GammaOriginName.clear();
b_GammaOriginKE.clear();

WaveV.clear();
b_ev_PMTID = -1;
b_triggerTime = 0;

  b_dEdX.clear();
  b_dE.clear();
  b_nPh.clear();
  b_BackstepN.clear();
  
  b_killOpticalPh_X.clear();
  b_killOpticalPh_Y.clear();
  b_killOpticalPh_Z.clear();
  
  b_MC_Edeposit = b_MC_Equench = 0;
  b_MC_Nscint = b_MC_Nreemit = b_MC_Ncerenkov = 0;
  b_Gen_X = b_Gen_Y = b_Gen_Z = 0;
  b_Gen_Px = b_Gen_Py = b_Gen_Pz = b_Gen_KE = 0;
  b_Gen_PdgId = 0;
  b_Ncap_GammaKE.clear();
  b_Ncap_SumGammaKE = b_Ncap_Edeposit = 0;
  b_Ncap_PdgId = 0;
  strcpy(b_Ncap_pName, "");
  strcpy(b_Ncap_Volume, "");
  b_Ncap_X = b_Ncap_Y = b_Ncap_Z = 0;
cout<<"ds->GetEVCount() "<<(ds->GetEVCount())<<endl;
if (ds->GetEVCount() > 0) {
    auto event = ds->GetEV(subev);
cout<<"event->GetPMTCount() "<<(event->GetPMTCount())<<endl;
    for (int i = 0, n = event->GetPMTCount(); i < n; ++i) {
      const auto pmt = event->GetPMT(i);
      const int iPMT = pmt->GetID();
      if (iPMT >= nPMT_) continue;
       
      if (saveWaveform_) {
  WaveV = pmt->GetWaveVector();
} else {
  WaveV.clear();
}

b_triggerTime = pmt->GetTriggerTime();
b_ev_PMTID = iPMT;

      b_PMT_Q[iPMT] = pmt->GetCharge();
      b_PMT_NPE_RENETESTDAQ[iPMT] = pmt->GetNPE();
      
      b_PMT_Q_Gd155[iPMT] = pmt->GetCharge_Gd155();
      
      b_PMT_Q_Gd157[iPMT] = pmt->GetCharge_Gd157();   
      
      b_PMT_Q_H[iPMT] = pmt->GetCharge_H();
      
      b_PMT_Q_gamma[iPMT] = pmt->GetCharge_gamma();
      
      b_PMT_Q_neutron[iPMT] = pmt->GetCharge_neutron();

      b_PMT_NPE_RENETESTDAQ_Gd155[iPMT] = pmt->GetNPE_Gd155();
      
      b_PMT_NPE_RENETESTDAQ_Gd157[iPMT] = pmt->GetNPE_Gd157();   
      
      b_PMT_NPE_RENETESTDAQ_H[iPMT] = pmt->GetNPE_H();
      
      b_PMT_NPE_RENETESTDAQ_gamma[iPMT] = pmt->GetNPE_gamma();
      
      b_PMT_NPE_RENETESTDAQ_neutron[iPMT] = pmt->GetNPE_neutron();
      
      b_PMT_NPE_RENETESTDAQ_Co60gamma_1_173[iPMT] = pmt->GetNPE_Co60gamma_1_173();
      b_PMT_NPE_RENETESTDAQ_Co60gamma_1_333[iPMT] = pmt->GetNPE_Co60gamma_1_333();
      
      b_PMT_KE[iPMT] = pmt->GetKE();
      
      b_PMT_Q_Co60gamma_1_173[iPMT] = pmt->GetCharge_Co60gamma_1_173();
      b_PMT_Q_Co60gamma_1_333[iPMT] = pmt->GetCharge_Co60gamma_1_333();
      
      b_PMT_T[iPMT] = pmt->GetTime();
      b_PMT_DigiT[iPMT] = pmt->GetDigitizedTime();
      b_PMT_DigiQ[iPMT] = pmt->GetDigitizedCharge();
         
    }
    } else {
    // No EV case: keep EV-related values empty/default
  b_subEvent = -1;
  b_triggerTime = 0;
  b_ev_PMTID = -1;
  WaveV.clear();
}
 
  const std::set<std::string> particleNames = {"deuteron", "Gd155", "Gd156", "Gd157", "Gd158",
                                               "Gd159",    "Gd160", "C12",   "C13"};
                                               
  const std::set<std::string> particleNames_nGd = {"Gd155", "Gd156", "Gd157", "Gd158",
                                               "Gd159",    "Gd160"};                                      

  auto track_Ncap = mcEvent->GetMCTrack(0);
  const std::string pName_Ncap = track_Ncap->GetParticleName();
  auto step_Ncap = track_Ncap->GetMCTrackStep(track_Ncap->GetMCTrackStepCount() - 1);
  strncpy(b_Ncap_Volume, (step_Ncap->GetVolume()).c_str(), sizeof(b_Ncap_Volume) - 1);

  auto endPoint_Ncap = step_Ncap->GetEndpoint();
  b_Ncap_X = endPoint_Ncap.X();
  b_Ncap_Y = endPoint_Ncap.Y();
  b_Ncap_Z = endPoint_Ncap.Z();

  if (verbosity_ > 0) cout << "mcEvent->GetMCTrackCount() " << mcEvent->GetMCTrackCount() << endl;
  n_neutrons = 0;
  b_NeutronCaptureTime_nGd.clear();
  b_NeutronCaptureTime_H.clear();
     
        // Modify the map in the run action
        Gsim* gsim = Gsim::GetInstance();
        int opticalphotonN = 0;
        
        int AbsorptionN = 0;
        int StepTooSmallN = 0;
        int NoRINDEXN = 0;
        int FresnelRefractionN = 0;
        int OtherN = 0; 
        int SameMaterialN = 0;
         int PrintKey = 0;
      int PMTTurchN = 0;    
  for (int iTrack = 0, nTrack = mcEvent->GetMCTrackCount(); iTrack < nTrack; ++iTrack) {
    auto track = mcEvent->GetMCTrack(iTrack);
    const std::string pName = track->GetParticleName();
    const int pPDG = track->GetPDGCode();
    if(pName == "opticalphoton") opticalphotonN +=1;
    double sumKE = 0;
    double sumEdepot = 0;
    	//cout<<endl;
    
    	PrintKey = 0;
    	for (int iStep = 0, nStep = track->GetMCTrackStepCount(); iStep < nStep; ++iStep) {
    	auto step = track->GetMCTrackStep(iStep);
    	if(pName == "opticalphoton" && step->GetProcess() == "G4FastSimulationManagerProcess") PrintKey=1;
    	//if(pName == "opticalphoton" && (step->GetPostVolume() == "inner_pmts_pmtenv_0" || step->GetPostVolume() == "inner_pmts_pmtenv_1")) PrintKey=1;
    	}
    	
    double PreviousX = 1e9;
    double PreviousY = 1e9;
    double PreviousZ = 1e9;
    
    double dX = 0.;
    	
    for (int iStep = 0, nStep = track->GetMCTrackStepCount(); iStep < nStep; ++iStep) {
      auto step = track->GetMCTrackStep(iStep);
      auto stepLast = track->GetMCTrackStep(nStep-1);
      TVector3 pos = step->GetEndpoint();
      if(track->GetParentID() == 0){
      	if(iStep ==0){
      		StartPPDGV.push_back(pPDG);
      		StartPKEV.push_back(step->GetKE());
      		//cout<<"vertex KE: "<<step->GetKE()<<endl;
      	}else if(iStep == nStep-1){
      		//cout<<pos.X()<<" "<<pos.Y()<<" "<<pos.Z()<<endl;
      		//cout<<"Last vertex KE: "<<step->GetKE()<<endl;
      		b_Gen_LastKE = step->GetKE();
      		b_Gen_LastX = pos.X();
      		b_Gen_LastY = pos.Y();
      		b_Gen_LastZ = pos.Z();
      	}   		
      }
      
      
      if(iStep ==track->GetMCTrackStepCount()-1){  	
    if (pName == "e-") {
   	   	  b_betaKE = step->GetKE();
   	   }  	   
    }   	
    
    double energyMeV = step->GetKE(); 
double wavelength_nm = (energyMeV > 0.0) ? 1239.841984 / (energyMeV * 1.0e6) : 0.0;
    //if(iStep ==0) b_wavelength.push_back(wavelength_nm);
      //if(pName == "opticalphoton" && stepLast->GetBoundaryStatus() =="NoRINDEX" && stepLast->GetProcess() == "Transportation") cout<<iStep<<" "<<step->GetProcess()<<" "<<step->GetStatus()<<" "<<step->GetBoundaryStatus()<<" " << step->GetVolume() << " to " << step->GetPostVolume() << " pos=(" << pos.X() << ", " << pos.Y() << ", " << pos.Z() << ") mm" << " λ=" << wavelength_nm << " nm"<<endl;
      
      //if(pName == "opticalphoton" && (iStep == nStep-1) && step->GetBoundaryStatus() == "NoRINDEX" && step->GetProcess() == "Transportation") cout<<iStep<<" "<<step->GetProcess()<<" "<<step->GetStatus()<<" "<<step->GetBoundaryStatus()<<" " << step->GetVolume() << " to " << step->GetPostVolume() << " pos=(" << pos.X() << ", " << pos.Y() << ", " << pos.Z() << ") mm" << std::endl;
      
      //if(pName == "opticalphoton"  && stepLast->GetBoundaryStatus() =="NoRINDEX" && (iStep == nStep-1)) cout<<iStep<<" "<<step->GetProcess()<<" "<<step->GetStatus()<<" "<<step->GetBoundaryStatus()<<" " << step->GetVolume() << " to " << step->GetPostVolume() << " pos=(" << pos.X() << ", " << pos.Y() << ", " << pos.Z() << ") mm" << std::endl;
      
      //if(PrintKey == 1 &&pName == "opticalphoton") cout<<iStep<<" "<<step->GetProcess()<<" "<<step->GetStatus()<<" "<<step->GetBoundaryStatus()<<" " << step->GetVolume() << " to " << step->GetPostVolume() << " pos=(" << pos.X() << ", " << pos.Y() << ", " << pos.Z() << ") mm" << " λ=" << wavelength_nm << " nm"<< " t=" << step->GetGlobalTime() << " ns"<<endl;
         
      //cout<<iStep<<" "<<step->GetProcess()<<" "<<step->GetStatus()<<" "<<step->GetBoundaryStatus() <<"Volume: "<< step->GetVolume() << " to " << step->GetPostVolume() <<" pos=(" << pos.X() << ", " << pos.Y() << ", " << pos.Z() << ")"<<endl;
     
     //
     
     //KillingPhotons
     
      //if(pName == "opticalphoton" && (iStep == nStep-1)) cout<<iStep<<" "<<step->GetProcess()<<" "<<step->GetStatus()<<" "<<step->GetBoundaryStatus() <<"Volume: "<< step->GetVolume() << " to " << step->GetPostVolume() <<"   pos=(" << pos.X() << ", " << pos.Y() << ", " << pos.Z() << ")"<<endl;
      
      Gsim* gsim = Gsim::GetInstance();

if (pName == "gamma" && iStep == 0) {
    double KE = step->GetKE();

    int parentID = track->GetParentID();
/*
    if (parentID == 0) {
        const auto mcParticle = mcEvent->GetMCParticle(0);

        cout << "gamma KE = " << KE
             << " | parent = " << mcParticle->GetParticleName()
             << " (primary)"
             << endl;
    } else {
        int parentIndex = gsim->Trackid_TrackIndexMap[parentID];
        auto parentTrack = mcEvent->GetMCTrack(parentIndex);

        cout << "gamma KE = " << KE
             << " | parent = " << parentTrack->GetParticleName()
             << endl;
    }
    
    if (pName == "gamma" && iStep == 0) {
    std::cout << "[GAMMA ORIGIN CHECK] "
              << "KE=" << step->GetKE()
              << " | origin=" << track->GetDecayOriginName()
              << " | creator=" << track->GetTrackCreatorProcessName()
              << std::endl;
}
*/

if (pName == "gamma" &&
    iStep == 0 &&
    track->GetTrackCreatorProcessName() == "start")
{
    // peak identification용 gamma
    
    
    b_GammaOriginKE.push_back(step->GetKE());
    b_GammaOriginName.push_back(track->GetDecayOriginName());
    
    
    std::cout << "[GAMMA ORIGIN CHECK] "
              << "KE=" << step->GetKE()
              << " | origin=" << track->GetDecayOriginName()
              << " | creator=" << track->GetTrackCreatorProcessName()
              << std::endl;
}


}
      
      if(pName == "opticalphoton" && (iStep == nStep-1)){
      
      //b_killOpticalPh_X.push_back(pos.X());
      //b_killOpticalPh_Y.push_back(pos.Y());
      //b_killOpticalPh_Z.push_back(pos.Z());
        
        if( step->GetBoundaryStatus() == "Absorption") AbsorptionN += 1;
        if( step->GetBoundaryStatus() == "StepTooSmall") StepTooSmallN += 1;
        if( step->GetBoundaryStatus() == "NoRINDEX") NoRINDEXN += 1;
        if( step->GetBoundaryStatus() == "FresnelRefraction") FresnelRefractionN += 1;
        if( step->GetBoundaryStatus() == "Other") OtherN += 1; 
        if( step->GetBoundaryStatus() == "SameMaterial") SameMaterialN += 1; 
        if(PrintKey == 1) PMTTurchN += 1;
      }
   
   ////////////////////////
      
         dX = std::sqrt(
   	 std::pow(pos.X() - PreviousX, 2) +
   	 std::pow(pos.Y() - PreviousY, 2) +
   	 std::pow(pos.Z() - PreviousZ, 2));
   	 
   	/*if(iStep == nStep-1 && pName == "gamma" && track->GetParentID() == 0){
   		cout<<"Last Gamma: "<<step->GetVolume()<<endl;
   	}*/

	// Compute dE/dx: energy deposited per unit length
	//if(pName != "opticalphoton" && step->GetDepositedEnergy() > 0 && dX > 0){
	//cout<<"pName "<<pName<<endl;
	//if(pName == "e-" && step->GetDepositedEnergy() > 0 && dX > 0){
		//b_dEdX.push_back(step->GetDepositedEnergy() / dX);
		//b_dE.push_back(step->GetDepositedEnergy());
		//b_BackstepN.push_back(track->GetMCTrackStepCount()-iStep-1);
		//cout<<track->GetMCTrackStepCount()-iStep-1<<endl;
		//cout<<iStep<<"++++++++++++++++++++++dEdX "<<step->GetDepositedEnergy() / dX<<" "<<step->GetDepositedEnergy()<<" "<<dX<<" "<<pName<<endl;
		//b_nPh.push_back(step->GetNOpticalPhoton());
		//cout<<"nPh: "<<nPh<<endl;
		//cout<<endl;
	//}
	// Update previous position for the next step
	PreviousX = pos.X();
	PreviousY = pos.Y();
	PreviousZ = pos.Z();
      
//////////////////////////  
    
      if (step->GetProcess() != "nCapture") continue;
      const std::string stepPName = track->GetParticleName();
      if (particleNames.find(pName) != particleNames.end()) {
        b_Ncap_PdgId = track->GetPDGCode();
        strncpy(b_Ncap_pName, track->GetParticleName().c_str(), sizeof(b_Ncap_pName) - 1);
      }
      //////////////////////////////////////////////////
      
      if(iStep == 0){     	
      	
      	int parentID = track->GetParentID();	
      	int parentTrackID = -1;
      	
      	if(particleNames_nGd.find(pName) != particleNames_nGd.end() || pName == "deuteron"){
  			  for (int i1 = 0; i1 < nTrack; ++i1) {
     			   const auto mcTrackP_sub = mcEvent->GetMCTrack(i1);
     			   if (mcTrackP_sub->GetID() == parentID) {
        			    parentTrackID = i1;
         			   break;
      				  }
   			 }
    	  	 	  	 
    	  	 auto parentTrack = mcEvent->GetMCTrack(parentTrackID);
    	         auto step_sub = parentTrack->GetMCTrackStep(0);
    	         
    	         
    	  if (particleNames_nGd.find(pName) != particleNames_nGd.end()) {
    	  	 b_NeutronCaptureTime_nGd.push_back((step->GetGlobalTime())-(step_sub->GetGlobalTime()));
    	  	 n_neutrons++;
    	  }
    	  
   	   //H Capture
   	   if (pName == "deuteron") {
   	   	  b_NeutronCaptureTime_H.push_back((step->GetGlobalTime())-(step_sub->GetGlobalTime()));
   	   	  n_neutrons++;
   	   }
   	   
   	   }
      }
//////////////////////////////////////////

      if (pName == "gamma") b_Ncap_GammaKE.push_back(step->GetKE());
      if (pName == "gamma" || pName == "e-") sumKE += step->GetKE();
      sumEdepot += step->GetDepositedEnergy();
       
      if (verbosity_ > 0)
        cout << iTrack << ' ' << iStep << ' ' << pName << ' ' << stepPName << ' ' << step->GetKE() << endl;
    }

    b_Ncap_SumGammaKE += sumKE;
    b_Ncap_Edeposit += sumEdepot;
  }
  const auto mcSummary = mcEvent->GetMCSummary();
  const double energyDep = mcSummary->GetTotalScintEdep();
  b_MC_Edeposit = energyDep;

  const double energyDep_quenched = mcSummary->GetTotalScintEdepQuenched();
  b_MC_Equench = energyDep_quenched;

  b_MC_Nscint = mcSummary->GetNumScintPhoton();
  b_MC_Nreemit = mcSummary->GetNumReemitPhoton();
  b_MC_Ncerenkov = mcSummary->GetNumCerenkovPhoton();

  const auto mcParticle = mcEvent->GetMCParticle(0);
  b_Gen_PdgId = mcParticle->GetPDGCode();

  const auto particlePos = mcParticle->GetPosition();
  b_Gen_X = particlePos.X();
  b_Gen_Y = particlePos.Y();
  b_Gen_Z = particlePos.Z();
  b_Gen_T = mcParticle->GetTime();

  const auto momentum = mcParticle->GetMomentum();
  b_Gen_Px = momentum.X();
  b_Gen_Py = momentum.Y();
  b_Gen_Pz = momentum.Z();
  b_Gen_KE = mcParticle->GetKE();

  const int nMCPMT = mcEvent->GetMCPMTCount();
  for (int iPMT = 0; iPMT < nMCPMT; ++iPMT) {
    auto mcPMT = mcEvent->GetMCPMT(iPMT);
    const int pmtID = mcPMT->GetID();
    if (iPMT >= nPMT_) {
      if (verbosity_ > 0) cerr << "!!! Wrong PMT ID number " << iPMT << " >= " << nPMT_ << ". Skip this PMT\n";
      continue;
    }
    const int nHit = mcPMT->GetMCPhotonCount();
    b_PMT_NPE[pmtID] += nHit;
    
    //260721
    for (int iPhoton = 0; iPhoton < nHit; ++iPhoton) {
        auto mcPhoton = mcPMT->GetMCPhoton(iPhoton);

        //b_PMT_FrontEndTime[pmtID].push_back(
          //  mcPhoton->GetFrontEndTime()
        //);
        
        //b_PMT_HitTime[pmtID].push_back(
        //    mcPhoton->GetHitTime()
        //);
        
    }
  }
  
  if(opticalphotonN > 0){
  
  cout<<endl;
  cout<<"AbsorptionN "<<AbsorptionN <<" "<<double(AbsorptionN)/double(opticalphotonN)<<endl;
  cout<<"StepTooSmallN "<<StepTooSmallN<<" "<<double(StepTooSmallN)/double(opticalphotonN)<<endl;
  cout<<"NoRINDEXN "<<NoRINDEXN<<" "<<double(NoRINDEXN)/double(opticalphotonN)<<endl;
  cout<<"FresnelRefractionN "<<FresnelRefractionN<<" "<<double(FresnelRefractionN)/double(opticalphotonN)<<endl;
  cout<<"OtherN "<<OtherN<<" "<<double(OtherN)/double(opticalphotonN)<<endl;
  cout<<"SameMaterialN "<<SameMaterialN<<" "<<double(SameMaterialN)/double(opticalphotonN)<<endl;
  cout<<"Sum "<<AbsorptionN+StepTooSmallN+NoRINDEXN+FresnelRefractionN+OtherN+SameMaterialN<<endl;
  
  cout<<endl;
  
  cout<<"PMT NPE "<<b_PMT_NPE[0]+b_PMT_NPE[1]<<endl;
  cout<<"PMTTurchN "<<PMTTurchN<<endl;
  cout<<"opticalphotonN "<<opticalphotonN<<endl;
  cout<<"NPE_opticalphoton "<< (b_PMT_NPE[0]+b_PMT_NPE[1])/opticalphotonN <<endl;
  cout<<"NPE_PMTTurchN "<< (b_PMT_NPE[0]+b_PMT_NPE[1])/PMTTurchN <<endl;
  cout<<"PMTTurchN/opticalphoton "<< double(PMTTurchN)/double(opticalphotonN) <<endl;
  
  b_NPE_PMTTurchN = (b_PMT_NPE[0]+b_PMT_NPE[1])/PMTTurchN ;
  
  b_PMTTurchN_opticalphoton = double(PMTTurchN)/double(opticalphotonN);
  
  b_NPE_opticalphoton = (b_PMT_NPE[0]+b_PMT_NPE[1])/opticalphotonN;
  
  b_Absorption_opticalphoton=double(AbsorptionN)/double(opticalphotonN);
  b_StepTooSmall_opticalphoton=double(StepTooSmallN)/double(opticalphotonN);
  b_NoRINDEX_opticalphoton=double(NoRINDEXN)/double(opticalphotonN);
  b_FresnelRefraction_opticalphoton=double(FresnelRefractionN)/double(opticalphotonN);
  b_Other_opticalphoton=double(OtherN)/double(opticalphotonN);

  cout<<endl;
  
  }
  
  outTree_->Fill();
  }

  return Processor::OK;
}

}  // namespace RAT
