// Run with: root -l -q firstAna_nanogen_weight_lastCopy.C+

#include <iostream>
#include <cmath>
#include <TFile.h>
#include <TTree.h>
#include <TChain.h>
#include <TH1F.h>
#include <TH2F.h>
#include <TH3F.h>
#include <TLorentzVector.h>
#include <TString.h>

void ana_nanogen_reweight_v1(){
  //Use TChain to read multiple files from the same process
  TChain *mytree = new TChain("Events");
  mytree->Add("/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/reweightTest/*.root");
  
//  "LHEGS_nanogen_*.root");

  std::cout << "Total files added: " << mytree->GetListOfFiles()->GetEntries() << std::endl;

  //data collections and types
  //For LHE ana
  Int_t nLHEPart;
  Int_t LHEPart_pdgId[5000];
  Int_t LHEPart_status[5000];
  Int_t LHEPart_spin[5000];
  Float_t LHEPart_pt[5000];
  Float_t LHEPart_eta[5000];
  Float_t LHEPart_phi[5000];
  Float_t LHEPart_mass[5000];
  Float_t LHEPart_incomingpz[5000];
  Float_t LHEWeight_originalXWGTUP;
  Int_t nLHEReweightingWeight;
  Float_t LHEReweightingWeight[50];

  //For Generated particles
  Int_t nGenPart;
  Int_t GenPart_pdgId[5000];
  Float_t GenPart_pt[5000];
  Float_t GenPart_eta[5000];
  Float_t GenPart_phi[5000];
  Float_t GenPart_mass[5000];
  UShort_t GenPart_statusFlags[5000];
  Int_t GenPart_status[5000];
  Float_t genWeight;

  //For gen jets
  Int_t nGenJet;
  UChar_t GenJet_hadronFlavour[5000];
  Short_t GenJet_partonFlavour[5000];
  Float_t GenJet_pt[5000];
  Float_t GenJet_eta[5000];


  //Branches
  mytree->SetBranchAddress("nLHEPart", &nLHEPart);
  mytree->SetBranchAddress("LHEPart_pdgId", &LHEPart_pdgId);
  mytree->SetBranchAddress("LHEPart_status", &LHEPart_status);
  mytree->SetBranchAddress("LHEPart_spin", &LHEPart_spin);
  mytree->SetBranchAddress("LHEPart_pt", &LHEPart_pt);
  mytree->SetBranchAddress("LHEPart_eta", &LHEPart_eta);
  mytree->SetBranchAddress("LHEPart_phi", &LHEPart_phi);
  mytree->SetBranchAddress("LHEPart_mass", &LHEPart_mass);
  mytree->SetBranchAddress("LHEPart_incomingpz", &LHEPart_incomingpz);
  mytree->SetBranchAddress("LHEWeight_originalXWGTUP", &LHEWeight_originalXWGTUP);
  mytree->SetBranchAddress("nLHEReweightingWeight", &nLHEReweightingWeight);
  mytree->SetBranchAddress("LHEReweightingWeight", &LHEReweightingWeight);

  mytree->SetBranchAddress("nGenPart", &nGenPart);
  mytree->SetBranchAddress("GenPart_pdgId", &GenPart_pdgId);
  mytree->SetBranchAddress("GenPart_pt", &GenPart_pt);
  mytree->SetBranchAddress("GenPart_eta", &GenPart_eta);
  mytree->SetBranchAddress("GenPart_phi", &GenPart_phi);
  mytree->SetBranchAddress("GenPart_mass", &GenPart_mass);
  mytree->SetBranchAddress("GenPart_statusFlags", &GenPart_statusFlags);
  mytree->SetBranchAddress("GenPart_status", &GenPart_status);
  mytree->SetBranchAddress("genWeight", &genWeight);

  mytree->SetBranchAddress("nGenJet", &nGenJet);
  mytree->SetBranchAddress("GenJet_hadronFlavour", &GenJet_hadronFlavour);
  mytree->SetBranchAddress("GenJet_partonFlavour", &GenJet_partonFlavour);
  mytree->SetBranchAddress("GenJet_pt", &GenJet_pt);
  mytree->SetBranchAddress("GenJet_eta", &GenJet_eta);

  //Output file
  TFile *fout = new TFile("my_histograms_weighted_FC.root", "RECREATE");

  //Histograms definitions
  TH1F *hnGenPart = new TH1F("hnGenPart", "hnGenPart", 3000, 0., 3000.);
  TH1F *hGenPart_pdgId = new TH1F("hGenPart_pdgId", "hGenPart_pdgId", 3000, 0., 3000.);
  TH1F *hGenTau_pt = new TH1F("hGenTau_pt", "hGenTau_pt", 350, 0., 3500.);
  hnGenPart->Sumw2();
  hGenPart_pdgId->Sumw2();
  hGenTau_pt->Sumw2();

  TH1F *hmassGenZp_weight = new TH1F("hmassGenZp_weight", "hmassGenZp_weight", 4000, 0., 1000.);
  hmassGenZp_weight->Sumw2();

  //Test histograms for the 7 couplings (6 from LHEReweightingWeight + 1 nominal gzp=1.5)
  const int nCouplings = 7;
  const char* couplingNames[nCouplings] = {"gzp0p5", "gzp1p0", "gzp1p5", "gzp2p0", "gzp2p5", "gzp3p0", "gzp3p5"};
  TH1F *hmassGenZp_rew[nCouplings];
  for (int k = 0; k < nCouplings; k++) {
    hmassGenZp_rew[k] = new TH1F(Form("hmassGenZp_weight_%s", couplingNames[k]), Form("hmassGenZp_weight_%s", couplingNames[k]), 4000, 0., 1000.);
    hmassGenZp_rew[k]->Sumw2();
  }

  TH1F *hmassLheZp_weight = new TH1F("hmassLheZp_weight", "hmassLheZp_weight", 4000, 0., 1000.);
  hmassLheZp_weight->Sumw2();

  TH2F *hDeltaMass_lheMass = new TH2F("hDeltaMass_lheMass", "hDeltaMass_lheMass", 300, 0., 300., 4000, -2., 2.);
  hDeltaMass_lheMass->Sumw2();

  //b gen jets
  TH2F *nbJets_hadronFl_partonFl = new TH2F("nbJets_hadronFl_partonFl", "nbJets_hadronFl_partonFl", 11, -0.5, 10.5, 11, -0.5, 10.5);
  TH2F *hMass_vs_nBjetshadronFl = new TH2F("hMass_vs_nBjetshadronFl", "hMass_vs_nBjetshadronFl", 400, 0., 4000., 11, -0.5, 10.5); 
  TH2F *hMass_vs_nBjetspartonFl = new TH2F("hMass_vs_nBjetspartonFl", "hMass_vs_nBjetspartonFl", 400, 0., 4000., 11, -0.5, 10.5); 
  TH2F *hMass_vs_pairRapitidy = new TH2F("hMass_vs_pairRapitidy", "hMass_vs_pairRapitidy", 4000, 0., 1000., 100, -5., 5.); 
  TH2F *hBosRapPt = new TH2F("hBosRapPt", "Di-lepton p_{T} vs di-lepton rapidity", 100, 0., 200., 100, -5., 5.);
  nbJets_hadronFl_partonFl->Sumw2();
  hMass_vs_nBjetshadronFl->Sumw2();
  hMass_vs_nBjetspartonFl->Sumw2();
  hMass_vs_pairRapitidy->Sumw2();
  hBosRapPt->Sumw2();

  //theta CS
  TH1F *hCosThetaCS = new TH1F("hCosThetaCS", "cos(#theta*)", 100, -1., 1.);
  TH2F *hCosThetaCS_bosonPt = new TH2F("hCosThetaCS_bosonPt", "cos(#theta*) vs dilepton p_{T}", 100, 0., 200., 100, -1., 1.);
  TH2F *hCosThetaCS_bosonMass = new TH2F("hCosThetaCS_bosonMass", "cos(#theta*) vs mass(#tau-#tau+)", 500, 0., 1000., 100, -1., 1.);
  hCosThetaCS->Sumw2();
  hCosThetaCS_bosonPt->Sumw2();
  hCosThetaCS_bosonMass->Sumw2();
  
  TH1F *hcos2thetaCS = new TH1F("hcos2thetaCS", "cos^{2}(#theta*)", 50, 0., 1.);
  TH1F *hsin2thetaCS = new TH1F("hsin2thetaCS", "sin^{2}(#theta*)", 50, 0., 1.);
  TH1F *hsin2theta_tp = new TH1F("hsin2theta_tp", "sin^{2}(#theta*) like cmssw", 50, 0., 1.);
  hcos2thetaCS->Sumw2();
  hsin2thetaCS->Sumw2();
  hsin2theta_tp->Sumw2();
 
  TH3F *hCosTheta_Mass_rap = new TH3F("hCosTheta_Mass_rap", "mass(#tau-#tau+) vs cos(#theta*) and pair_rapidity", 50, -1., 1., 50, -2.5, 2.5, 100, 0., 1000.); //x-cos, y-rap, z-mass
  hCosTheta_Mass_rap->Sumw2();

  //Main analysis part and loop over the events
  Long64_t nentries = mytree->GetEntries();
  std::cout << "Total number of events across all files: " << nentries << std::endl;

  Float_t myGenWeight = -99.;
  Double_t sumW = 0.0;
  Double_t myWeightScale = 0.0;

  Double_t sumW_rew[nCouplings] = {0.0};
  Double_t myWeightScale_rew[nCouplings] = {0.0};
  Double_t eventWeights_rew[nCouplings] = {0.0};

  Float_t myLheWeight = -99.;
  Double_t sumLheW = 0.0;
  Double_t myLheWeightScale = 0.0;
  const double mtau = 1.77686;

  for (Long64_t i = 0; i < nentries; i++){
    if (i % 100000 == 0) std::cout << "Processing event: " << i << " / " << nentries << std::endl;

    mytree->GetEntry(i);

    myLheWeight = LHEWeight_originalXWGTUP;
    sumLheW += LHEWeight_originalXWGTUP;

    int nLheTauM = 0;
    int nLheTauP = 0;
    Int_t myLhepdg = -99;
    TLorentzVector lheZp2tau, lheTauM, lheTauP;
    double massLheZp = -99.;
    double tauPairRap = -99.;
    double tauPairPt = -99.;
    double tauDeltaPairPt = -99.;

    myGenWeight = genWeight;
    sumW += genWeight;

    //Fill weights array in order: 0.5, 1.0, 1.5 (nominal), 2.0, 2.5, 3.0, 3.5
    eventWeights_rew[0] = myGenWeight * LHEReweightingWeight[0];
    eventWeights_rew[1] = myGenWeight * LHEReweightingWeight[1];
    eventWeights_rew[2] = myGenWeight; // nominal gzp = 1.5
    eventWeights_rew[3] = myGenWeight * LHEReweightingWeight[2];
    eventWeights_rew[4] = myGenWeight * LHEReweightingWeight[3];
    eventWeights_rew[5] = myGenWeight * LHEReweightingWeight[4];
    eventWeights_rew[6] = myGenWeight * LHEReweightingWeight[5];

    for (int k = 0; k < nCouplings; k++) {
      sumW_rew[k] += eventWeights_rew[k];
    }

    hnGenPart->Fill(nGenPart, myGenWeight);

    int nGenTau = 0;
    int nGenTauM = 0;
    int nGenTauP = 0;
    Int_t mypdg = -99;
    Float_t myTaupt = -99.;
    UShort_t gpflags = 99;
    TLorentzVector genZp2tau, genTauM, genTauP;
    TLorentzVector genDelta2tau;
    double massGenZp = -99.;
    double dt_qt = -99.; //for scalar product between the transversal components of genZp2tau and genDelta2tau
    
    //for cos(theta) in Collins-Soper frame
    double taplus = -999.;
    double taminus = -999.;
    double tabarplus = -999.;
    double tabarminus = -999.;
    double costhetaCS = -9.;
    double sin2thetaCS = -9.;
    double sin2theta_tp = -9.;

    int nBgenJets = 0;
    for(Int_t j = 0; j < nGenJet; j++){
      if(GenJet_hadronFlavour[j] == 5
      && GenJet_pt[j] > 30.
      && std::abs(GenJet_eta[j]) < 2.4
      ){
        nBgenJets++;
      }
    }

    int nBgenJets_PartFl = 0;
    for(Int_t j = 0; j < nGenJet; j++){
      if(std::abs(GenJet_partonFlavour[j]) == 5
      && GenJet_pt[j] > 30.
      && std::abs(GenJet_eta[j]) < 2.4
      ){
        nBgenJets_PartFl++;
      }
    }

    nbJets_hadronFl_partonFl->Fill(nBgenJets, nBgenJets_PartFl, myGenWeight);

    //lhe loop
    for(Int_t lhep = 0; lhep < nLHEPart; lhep++){
        myLhepdg = LHEPart_pdgId[lhep];
        if(myLhepdg == 15){
          lheTauM.SetPtEtaPhiM(LHEPart_pt[lhep], LHEPart_eta[lhep], LHEPart_phi[lhep], 0);
          nLheTauM++;
        }
        if(myLhepdg == -15){
          lheTauP.SetPtEtaPhiM(LHEPart_pt[lhep], LHEPart_eta[lhep], LHEPart_phi[lhep], LHEPart_mass[lhep]);
          nLheTauP++;
        }
    }//end LHE loop

    if(nLheTauM == 1 && nLheTauP == 1){
      lheZp2tau = lheTauM + lheTauP;
      massLheZp = lheZp2tau.M();
      hmassLheZp_weight->Fill(massLheZp, myLheWeight);
    }

    //gen particles loop
    for(Int_t gp = 0; gp < nGenPart; gp++){
        mypdg = GenPart_pdgId[gp];
        hGenPart_pdgId->Fill(mypdg, myGenWeight);
        gpflags = GenPart_statusFlags[gp];
        bool isFromHardProcess = gpflags & (1<<8);
        bool isFirstCopy = gpflags & (1<<12);

        if(std::abs(mypdg) == 15){
          //case first copy and from hard process
          if(isFirstCopy && isFromHardProcess){
            myTaupt = GenPart_pt[gp];
            hGenTau_pt->Fill(myTaupt, myGenWeight);
            nGenTau++;
            if(mypdg == 15){
              genTauM.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], mtau);
              nGenTauM++;
            }
            if(mypdg == -15){
              genTauP.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], mtau);
              nGenTauP++;
            }
          }//is first copy
        }//end tau genpart
    }//end nGenPart

    if(nGenTauM == 1 && nGenTauP == 1){
      genZp2tau = genTauM + genTauP;
      genDelta2tau = genTauM - genTauP;
      massGenZp = genZp2tau.M();
      tauPairRap = genZp2tau.Rapidity();
      tauPairPt = genZp2tau.Pt();
      tauDeltaPairPt = genDelta2tau.Pt();
      
      hMass_vs_nBjetshadronFl->Fill(massGenZp, nBgenJets, myGenWeight);
      hMass_vs_nBjetspartonFl->Fill(massGenZp, nBgenJets_PartFl, myGenWeight);
      
      hmassGenZp_weight->Fill(massGenZp, myGenWeight);
      for (int k = 0; k < nCouplings; k++) {
        hmassGenZp_rew[k]->Fill(massGenZp, eventWeights_rew[k]);
      }

      hMass_vs_pairRapitidy->Fill(massGenZp, tauPairRap, myGenWeight);
      hBosRapPt->Fill(tauPairPt, tauPairRap, myGenWeight);
      
      taplus  = 1.0 / std::sqrt(2.0) * (genTauM.Energy() + genTauM.Pz());
      taminus = 1.0 / std::sqrt(2.0) * (genTauM.Energy() - genTauM.Pz());
      tabarplus  = 1.0 / std::sqrt(2.0) * (genTauP.Energy() + genTauP.Pz());
      tabarminus = 1.0 / std::sqrt(2.0) * (genTauP.Energy() - genTauP.Pz());
      costhetaCS = 2.0 / (massGenZp * std::sqrt(massGenZp*massGenZp + tauPairPt*tauPairPt)) * (taplus*tabarminus - taminus*tabarplus);
      costhetaCS *= (tauPairRap >= 0.0 ? 1.0 : -1.0);
      hCosThetaCS->Fill(costhetaCS, myGenWeight);
      hCosThetaCS_bosonPt->Fill(tauPairPt, costhetaCS, myGenWeight);
      hCosThetaCS_bosonMass->Fill(massGenZp, costhetaCS, myGenWeight);
      hCosTheta_Mass_rap->Fill(costhetaCS, tauPairRap, massGenZp, myGenWeight);
      
      sin2thetaCS = (1 - costhetaCS*costhetaCS);
      hcos2thetaCS->Fill(costhetaCS*costhetaCS, myGenWeight);
      hsin2thetaCS->Fill(sin2thetaCS, myGenWeight);
      
      dt_qt = genDelta2tau.X() * genZp2tau.X() + genDelta2tau.Y() * genZp2tau.Y();
      sin2theta_tp = std::pow((tauDeltaPairPt/massGenZp), 2) - (1. * std::pow(dt_qt, 2))/(std::pow(massGenZp, 2)*(std::pow(massGenZp, 2) + std::pow(tauPairPt, 2)));
      hsin2theta_tp->Fill(sin2theta_tp, myGenWeight);
    }

    if (massLheZp > 0 && massGenZp > 0){
      hDeltaMass_lheMass->Fill(massLheZp, (massLheZp - massGenZp), myGenWeight);
    }

  }//end main loop over the entries

  //reweight the main histos
  myWeightScale = sumW / nentries;
  std::cout << "sumW = " << sumW << std::endl;
  std::cout << "average weight = " << myWeightScale << std::endl;

  for (int k = 0; k < nCouplings; k++) {
    myWeightScale_rew[k] = sumW_rew[k] / nentries;
    std::cout << "Coupling " << couplingNames[k] << ": sumW = " << sumW_rew[k] << ", average weight = " << myWeightScale_rew[k] << std::endl;
    hmassGenZp_rew[k]->Scale(1. / myWeightScale_rew[k]);
  }
  
  hnGenPart->Scale(1./myWeightScale);
  hGenPart_pdgId->Scale(1./myWeightScale);
  hGenTau_pt->Scale(1./myWeightScale);
  hmassGenZp_weight->Scale(1./myWeightScale);

  myLheWeightScale = sumLheW / nentries;
  std::cout << "sumLheW = " << sumLheW << std::endl;
  std::cout << "average lhe weight = " << myLheWeightScale << std::endl;
  
  hmassLheZp_weight->Scale(1./myLheWeightScale);

  hDeltaMass_lheMass->Scale(1./myWeightScale);
  nbJets_hadronFl_partonFl->Scale(1./myWeightScale);
  hMass_vs_nBjetshadronFl->Scale(1./myWeightScale);
  hMass_vs_nBjetspartonFl->Scale(1./myWeightScale);
  hMass_vs_pairRapitidy->Scale(1./myWeightScale);
  hBosRapPt->Scale(1./myWeightScale);

  hCosThetaCS->Scale(1./myWeightScale);
  hCosThetaCS_bosonPt->Scale(1./myWeightScale);
  hCosThetaCS_bosonMass->Scale(1./myWeightScale);
  
  hCosTheta_Mass_rap->Scale(1./myWeightScale);
  
  hcos2thetaCS->Scale(1./myWeightScale);
  hsin2thetaCS->Scale(1./myWeightScale);
  hsin2theta_tp->Scale(1./myWeightScale);
  
  fout->mkdir("myFirstFolder");
  fout->cd("myFirstFolder");
  hnGenPart->Write();
  hGenPart_pdgId->Write();
  hGenTau_pt->Write();

  hmassGenZp_weight->Write();
  for (int k = 0; k < nCouplings; k++) {
    hmassGenZp_rew[k]->Write();
  }
  hmassLheZp_weight->Write();
  hDeltaMass_lheMass->Write();
  nbJets_hadronFl_partonFl->Write();
  hMass_vs_nBjetshadronFl->Write();
  hMass_vs_nBjetspartonFl->Write();
  hMass_vs_pairRapitidy->Write();
  hBosRapPt->Write();
  
  hCosThetaCS->Write();
  hCosThetaCS_bosonPt->Write();
  hCosThetaCS_bosonMass->Write();
  
  hCosTheta_Mass_rap->Write();
  
  hcos2thetaCS->Write();
  hsin2thetaCS->Write();
  hsin2theta_tp->Write();
  
  fout->Close();
}
