void firstAna_nanogen_weight_lastCopy(){
TFile *myfile = TFile::Open(
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/v2_150/nanogen_M250_sm_v150_all.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/v2_150/nanogen_M250_sm_v150_M150_1000.root");
"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/v2_150/nanogen_M250_sm_v150_M1000.root");


//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_inter_gzp0p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_inter_gzp1p0.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_inter_gzp1p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_inter_gzp2p0.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_inter_gzp2p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_inter_gzp3p0.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_inter_gzp3p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500S_gzp0p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500S_gzp1p0.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500S_gzp1p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500S_gzp2p0.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500S_gzp2p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500S_gzp3p0.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500S_gzp3p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_500_sm.root");

/////////////// M 250 files 
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_sm.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M500/NANOGEN/nanogen_M500S_gzp0p5.root");

//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_sm.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250S_gzp0p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_inter_gzp0p5.root");

//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250S_gzp1.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_inter_gzp1.root");

//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250S_gzp1p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_inter_gzp1p5.root");

//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250S_gzp2.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_inter_gzp2.root");

//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_inter_gzp2p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250S_gzp2p5.root");

//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250S_gzp3.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_inter_gzp3.root");

//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250_inter_gzp3p5.root");
//"/eos/cms/store/user/mileva/bsm3g/RunIII2024Summer24/M250/NANOGEN/nanogen_M250S_gzp3p5.root");

TTree *mytree = (TTree*)myfile->Get("Events");
//TTree *myRuns = (TTree*)myfile->Get("Runs");
//myRuns->Print();

//.ls()
//mytree->Print();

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
  TH1F *hmassGenZp = new TH1F("hmassGenZp", "hmassGenZp", 4000, 0., 1000.);
  TH1F *hmassGenZp_weight = new TH1F("hmassGenZp_weight", "hmassGenZp_weight", 4000, 0., 1000.);
  hmassGenZp->Sumw2();
  hmassGenZp_weight->Sumw2();

  TH1F *hmassLheZp = new TH1F("hmassLheZp", "hmassLheZp", 4000, 0., 1000.);
  TH1F *hmassLheZp_weight = new TH1F("hmassLheZp_weight", "hmassLheZp_weight", 4000, 0., 1000.);
  hmassLheZp->Sumw2();
  hmassLheZp_weight->Sumw2();

  TH2F *(hDeltaMass_lheMass) = new TH2F("hDeltaMass_lheMass", "hDeltaMass_lheMass", 300, 0., 300., 4000, -2., 2.);

//b gen jets
  TH2F *nbJets_hadronFl_partonFl = new TH2F("nbJets_hadronFl_partonFl", "nbJets_hadronFl_partonFl", 11, -0.5, 10.5, 11, -0.5, 10.5);
  TH2F *hMass_vs_nBjetshadronFl = new TH2F("hMass_vs_nBjetshadronFl", "hMass_vs_nBjetshadronFl", 400, 0., 4000., 11, -0.5, 10.5); 
  TH2F *hMass_vs_nBjetspartonFl = new TH2F("hMass_vs_nBjetspartonFl", "hMass_vs_nBjetspartonFl", 400, 0., 4000., 11, -0.5, 10.5); 
  TH2F *hMass_vs_pairRapitidy = new TH2F("hMass_vs_pairRapitidy", "hMass_vs_pairRapitidy", 4000, 0., 1000., 101, -5., 5.); 
  TH2F *hBosRapPt = new TH2F("hBosRapPt", "Di-lepton p_{T} vs di-lepton rapidity", 100, 0., 200., 101, -5., 5.);

  // ORIGINAL: 101 bins creates an asymmetric bin around 0 when comparing with 50-bin sin^2(theta)
  // TH1F *hCosThetaCS = new TH1F("hCosThetaCS", "cos(#theta*)", 101, -1., 1.);
  // TH2F *hCosThetaCS_bosonPt = new TH2F("hCosThetaCS_bosonPt", "cos(#theta*) vs dilepton p_{T}", 100, 0., 200., 101, -1., 1.);
  // TH2F *hCosThetaCS_bosonMass = new TH2F("hCosThetaCS_bosonMass", "cos(#theta*) vs mass(#tau-#tau+)", 500, 0., 1000., 101, -1., 1.);
  // FIXED: Use 100 bins (even number) to align cleanly with 50 bins in [0, 1]
  TH1F *hCosThetaCS = new TH1F("hCosThetaCS", "cos(#theta*)", 100, -1., 1.);
  TH2F *hCosThetaCS_bosonPt = new TH2F("hCosThetaCS_bosonPt", "cos(#theta*) vs dilepton p_{T}", 100, 0., 200., 100, -1., 1.);
  TH2F *hCosThetaCS_bosonMass = new TH2F("hCosThetaCS_bosonMass", "cos(#theta*) vs mass(#tau-#tau+)", 500, 0., 1000., 100, -1., 1.);
  hCosThetaCS->Sumw2();
  hCosThetaCS_bosonPt->Sumw2();
  hCosThetaCS_bosonMass->Sumw2();
  
  TH1F *hcos2thetaCS = new TH1F("hcos2thetaCS", "cos^{2}(#theta*)", 50, 0., 1.);
  TH1F *hsin2thetaCS = new TH1F("hsin2thetaCS", "sin^{2}(#theta*)", 50, 0., 1.);
  TH1F *hsin4thetaCS = new TH1F("hsin4thetaCS", "sin^{4}(#theta*)", 50, 0., 1.);
  TH1F *hsin2theta_tp = new TH1F("hsin2theta_tp", "sin^{2}(#theta*) like cmssw", 50, 0., 1.);
  hcos2thetaCS->Sumw2();
  hsin2thetaCS->Sumw2();
  hsin4thetaCS->Sumw2();
  hsin2theta_tp->Sumw2();
  
  TH1F *hmassGenZp_SelCSRap = new TH1F("hmassGenZp_SelCSRap", "hmassGenZp_SelCSRap", 4000, 0., 1000.);
  hmassGenZp_SelCSRap->Sumw2();
  
//  TH3F *hCosTheta_Mass_rap = new TH3F("hCosTheta_Mass_rap", "mass(#tau-#tau+) vs cos(#theta*) and pair_rapidity", 101, -1., 1., 101, -5., 5., 500, 0., 1000.);	//x-cos, y-rap, z-mass
  TH3F *hCosTheta_Mass_rap = new TH3F("hCosTheta_Mass_rap", "mass(#tau-#tau+) vs cos(#theta*) and pair_rapidity", 50, -1., 1., 50, -2.5, 2.5, 100, 0., 1000.);	//x-cos, y-rap, z-mass

  hCosTheta_Mass_rap->Sumw2();

//Tcanvaces.q

//Main analysis part and loop over the events
//Long64_t nentries = mytree->GetEntries();
Int_t nentries = (Int_t)mytree->GetEntries();
cout << "Number of events in the file: " << nentries << endl;
Float_t myGenWeight = -99.;
Double_t sumW = 0.0;
Double_t myWeightScale = 0.0;

Float_t myLheWeight = -99.;
Double_t sumLheW = 0.0;
Double_t myLheWeightScale = 0.0;
const double mtau = 1.77686;

for (int i = 0; i<nentries; i++){
//for (int i = 0; i<1; i++){
//  cout << "entry: " << i << endl;

  mytree->GetEntry(i);

  myLheWeight = LHEWeight_originalXWGTUP;
  sumLheW += LHEWeight_originalXWGTUP;

  int nLheTau = 0;
  int nLheTauM = 0;
  int nLheTauP = 0;
  Int_t myLhepdg = -99;
  Float_t myLheTaupt = -99.;
//  UShort_t gpflags = 99;
//  Int_t myGpStatus = -99;
  TLorentzVector lheZp2tau, lheTauM, lheTauP;
  double massLheZp = -99.;
  double tauPairRap = -99.;
  double tauPairPt = -99.;
  double tauDeltaPairPt = -99.;

  myGenWeight = genWeight;
  sumW += genWeight;
  hnGenPart->Fill(nGenPart);

  int nGenTau = 0;
  int nGenTauM = 0;
  int nGenTauP = 0;
  Int_t mypdg = -99;
  Float_t myTaupt = -99.;
  UShort_t gpflags = 99;
  Int_t myGpStatus = -99;
  TLorentzVector genZp2tau, genTauM, genTauP;
  TLorentzVector genDelta2tau;
  double massGenZp = -99.;
  double dt_qt = -99.;		//for scalar product between the transversal components of genZp2tau and genDelta2tau, genZp2tau_T = (genZp2tau.X(), genZp2tau.Y()) and similar for the difference.
  
//for cos(theta) in Collins-Soper frame
  double taplus = -999.;		//= 1.0 / sqrt(2.0) * (ta1.e() + ta1.pz());	// .pz() or just .z()?
  double taminus = -999.;		//= 1.0 / sqrt(2.0) * (ta1.e() - ta1.z());
  double tabarplus = -999.;		//= 1.0 / sqrt(2.0) * (ta2.e() + ta2.z());	// to check tabar is ta2 or ta1
  double tabarminus = -999.; 		//= 1.0 / sqrt(2.0) * (tabar.e() - tabar.z());
  double costhetaCS= -9.;
  double sin2thetaCS = -9.;
  double sin4thetaCS = -9.;
  double sin2theta_tp = -9.;

  int nBgenJets = 0;
  // ORIGINAL: Shadowed loop variable 'i' and missed negative eta side (eta > -2.4)
  // for(unsigned int i = 0; i < nGenJet; i++){
  //   if(GenJet_hadronFlavour[i] == 5
  //   && GenJet_pt[i] > 30.
  //   && GenJet_eta[i] < 2.4
  //   ){
  //     nBgenJets++;
  //   }
  // }
  // FIXED: Use 'j' as loop index and fabs() for symmetric eta cut
  for(unsigned int j = 0; j < nGenJet; j++){
    if(GenJet_hadronFlavour[j] == 5
    && GenJet_pt[j] > 30.
    && fabs(GenJet_eta[j]) < 2.4
    ){
      nBgenJets++;
    }
  }

  int nBgenJets_PartFl = 0;
  // ORIGINAL:
  // for(unsigned int i = 0; i < nGenJet; i++){
  //   if(abs(GenJet_partonFlavour[i]) == 5
  //   && GenJet_pt[i] > 30.
  //   && GenJet_eta[i] < 2.4
  //   ){
  //     nBgenJets_PartFl++;
  //   }
  // }
  // FIXED:
  for(unsigned int j = 0; j < nGenJet; j++){
    if(abs(GenJet_partonFlavour[j]) == 5
    && GenJet_pt[j] > 30.
    && fabs(GenJet_eta[j]) < 2.4
    ){
      nBgenJets_PartFl++;
    }
  }
  //cout << "nGenJet = " << nGenJet << ";\tb GenJet_partonFlavour =" << nBgenJets_PartFl << ";\tb GenJet_hadronFlavour = "  << nBgenJets << std::endl;
  nbJets_hadronFl_partonFl->Fill(nBgenJets, nBgenJets_PartFl);

//  if(nBgenJets < 1)	//selection for at least 1 bjet
//    continue;

//lhe loop
  for(Int_t lhep= 0; lhep < nLHEPart; lhep++){
      myLhepdg = LHEPart_pdgId[lhep];
      if(myLhepdg==15){
//        lheTauM.SetPtEtaPhiM(LHEPart_pt[lhep], LHEPart_eta[lhep], LHEPart_phi[lhep], LHEPart_mass[lhep]);
        lheTauM.SetPtEtaPhiM(LHEPart_pt[lhep], LHEPart_eta[lhep], LHEPart_phi[lhep], 0);
        nLheTauM ++;
      }
      if(myLhepdg==-15){
        lheTauP.SetPtEtaPhiM(LHEPart_pt[lhep], LHEPart_eta[lhep], LHEPart_phi[lhep], LHEPart_mass[lhep]);
        nLheTauP ++;
      }
  }//end LHE loop
  if(nLheTauM==1 && nLheTauP==1){
    lheZp2tau = lheTauM + lheTauP;
    massLheZp = lheZp2tau.M();
    hmassLheZp->Fill(massLheZp);
    hmassLheZp_weight->Fill(massLheZp, myLheWeight);
  }

// gen particles loop
  for(Int_t gp= 0; gp < nGenPart; gp++){
      mypdg = GenPart_pdgId[gp];
      hGenPart_pdgId->Fill(mypdg);
      gpflags = GenPart_statusFlags[gp];
      myGpStatus = GenPart_status[gp];
      bool isLastCopy = gpflags &(1<<13);
      bool isFromHardProcess = gpflags &(1<<8);
      bool isFirstCopy = gpflags &(1<<12);
//      bool isLastCopybefFSR = gpflags &(1<<14);
//      bool isFromHardProcessbefFSR = gpflags &(1<<11);
      bool makeLC_HP = false;
      bool makeFC_HP = true;

      if(abs(mypdg)==15){
//my original case last copy and from hard process
        if(isLastCopy && isFromHardProcess&& makeLC_HP){
          myTaupt = GenPart_pt[gp];
          hGenTau_pt->Fill(myTaupt);
          nGenTau ++;
          if(mypdg==15){
//            genTauM.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], GenPart_mass[gp]);
            genTauM.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], mtau);
            nGenTauM ++;
          }
          if(mypdg==-15){
//            genTauP.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], GenPart_mass[gp]);
            genTauP.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], mtau);
            nGenTauP ++;
          }
        }//is last copy
//case first copy and from hard process
        if(isFirstCopy && isFromHardProcess && makeFC_HP){
          myTaupt = GenPart_pt[gp];
          hGenTau_pt->Fill(myTaupt);
          nGenTau ++;
          if(mypdg==15){
//            genTauM.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], GenPart_mass[gp]);
            genTauM.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], mtau);
            nGenTauM ++;
          }
          if(mypdg==-15){
//            genTauP.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], GenPart_mass[gp]);
            genTauP.SetPtEtaPhiM(GenPart_pt[gp], GenPart_eta[gp], GenPart_phi[gp], mtau);
            nGenTauP ++;
          }
        }//is first copy
      }//end tau genpart
  }//end nGenPart
  if(nGenTauM==1 && nGenTauP==1){
    genZp2tau = genTauM + genTauP;
    genDelta2tau = genTauM - genTauP;
    massGenZp = genZp2tau.M();
    tauPairRap = genZp2tau.Rapidity();
    tauPairPt = genZp2tau.Pt();
    tauDeltaPairPt = genDelta2tau.Pt();
    hmassGenZp->Fill(massGenZp);
    hMass_vs_nBjetshadronFl->Fill(massGenZp, nBgenJets);
    hMass_vs_nBjetspartonFl->Fill(massGenZp, nBgenJets_PartFl);
    hmassGenZp_weight->Fill(massGenZp, myGenWeight);
    hMass_vs_pairRapitidy->Fill(massGenZp, tauPairRap);
    hBosRapPt->Fill(tauPairPt, tauPairRap);
    
    taplus  = 1.0 / sqrt(2.0) * (genTauM.Energy() + genTauM.Pz());
    taminus = 1.0 / sqrt(2.0) * (genTauM.Energy() - genTauM.Pz());
    tabarplus  = 1.0 / sqrt(2.0) * (genTauP.Energy() + genTauP.Pz());	// .pz() or just .z()?
    tabarminus = 1.0 / sqrt(2.0) * (genTauP.Energy() - genTauP.Pz());

    // FIXED: Account for tau mass factor beta = sqrt(1 - 4*mtau^2/M^2) for exact cos(theta*) in [-1, 1]
    double beta2 = 1.0 - (4.0 * mtau * mtau) / (massGenZp * massGenZp);
    double beta = (beta2 > 0.0) ? sqrt(beta2) : 1.0;

    // ORIGINAL:
    // costhetaCS = 2.0 / (massGenZp * sqrt(massGenZp*massGenZp + tauPairPt*tauPairPt)) * (taplus*tabarminus - taminus*tabarplus);
    // FIXED: Divide by beta so massive taus span full [-1, 1] range
    costhetaCS = 2.0 / (beta * massGenZp * sqrt(massGenZp*massGenZp + tauPairPt*tauPairPt)) * (taplus*tabarminus - taminus*tabarplus);
    costhetaCS *= (tauPairRap >= 0.0 ? 1.0 : -1.0);

    hCosThetaCS->Fill(costhetaCS, myGenWeight);
    hCosThetaCS_bosonPt->Fill(tauPairPt, costhetaCS, myGenWeight);
    hCosThetaCS_bosonMass->Fill(massGenZp, costhetaCS, myGenWeight);
    hCosTheta_Mass_rap->Fill(costhetaCS, tauPairRap, massGenZp, myGenWeight);
    
    sin2thetaCS = (1-costhetaCS*costhetaCS);
    sin4thetaCS = sin2thetaCS*sin2thetaCS;

    // ORIGINAL: Missing myGenWeight in Fill()
    // hcos2thetaCS->Fill(costhetaCS*costhetaCS);
    // FIXED: Include myGenWeight consistently
    hcos2thetaCS->Fill(costhetaCS*costhetaCS, myGenWeight);
    hsin2thetaCS->Fill(sin2thetaCS, myGenWeight);
    hsin4thetaCS->Fill(sin4thetaCS, myGenWeight);
    
//check selection on central pair rapidity and cos theta CS for massive vector particle
    if(abs(costhetaCS)>=0.6){		// && abs(tauPairRap)<=0.5){
      hmassGenZp_SelCSRap->Fill(massGenZp, myGenWeight);
    }
    dt_qt = genDelta2tau.X() * genZp2tau.X() + genDelta2tau.Y() * genZp2tau.Y();

    // ORIGINAL: Massless approximation (can produce negative values for massive taus at low M) and missing weight
    // sin2theta_tp = pow((tauDeltaPairPt/massGenZp), 2) - (1. * pow(dt_qt, 2))/(pow(massGenZp, 2)*(pow(massGenZp, 2) + pow(tauPairPt, 2)));
    // hsin2theta_tp->Fill(sin2theta_tp);

    // FIXED: Exact massive-lepton form: sin^2(theta*) = 1 - cos^2(theta*_massless) / beta^2
    double sin2theta_massless = pow((tauDeltaPairPt/massGenZp), 2) - (1. * pow(dt_qt, 2))/(pow(massGenZp, 2)*(pow(massGenZp, 2) + pow(tauPairPt, 2)));
    double cos2theta_massless = 1.0 - sin2theta_massless;
    sin2theta_tp = 1.0 - (cos2theta_massless / beta2);
    if (sin2theta_tp < 0.0) sin2theta_tp = 0.0; // guard against floating-point underflow near 0
    hsin2theta_tp->Fill(sin2theta_tp, myGenWeight);
    
  }
  if ((massLheZp>0 && massGenZp>0)){
//    std::cout << "delta mass = " << massLheZp-massGenZp << std::endl;
    hDeltaMass_lheMass->Fill(massLheZp, (massLheZp-massGenZp));
  }

}//end main loop over the entries
    myWeightScale = sumW/nentries;
    std::cout << "sumW = " << sumW << std::endl;
    std::cout << "average weight = " << myWeightScale << std::endl;

    TH1F *hmassGenZp_weightNorm = (TH1F *)hmassGenZp_weight->Clone();
    hmassGenZp_weightNorm->SetNameTitle("hmassGenZp_weightNorm", "hmassGenZp_weightNorm");
    hmassGenZp_weightNorm->Scale(1./myWeightScale);

    myLheWeightScale = sumLheW/nentries;
    std::cout << "sumLheW = " << sumLheW << std::endl;
    std::cout << "average lhe weight = " << myLheWeightScale << std::endl;

    TH1F *hmassLheZp_weightNorm = (TH1F *)hmassLheZp_weight->Clone();
    hmassLheZp_weightNorm->SetNameTitle("hmassLheZp_weightNorm", "hmassLheZp_weightNorm");
    hmassLheZp_weightNorm->Scale(1./myLheWeightScale);
/////    
    TH1F *hCosThetaCS_weightNorm = (TH1F *)hCosThetaCS->Clone();
    hCosThetaCS_weightNorm->SetNameTitle("hCosThetaCS_weightNorm", "hCosThetaCS_weightNorm");
    hCosThetaCS_weightNorm->Scale(1./myWeightScale);

    TH2F *hCosThetaCS_bosonPt_weightNorm = (TH2F *)hCosThetaCS_bosonPt->Clone();
    hCosThetaCS_bosonPt_weightNorm->SetNameTitle("hCosThetaCS_bosonPt_weightNorm", "hCosThetaCS_bosonPt_weightNorm");
    hCosThetaCS_bosonPt_weightNorm->Scale(1./myWeightScale);

    TH2F *hCosThetaCS_bosonMass_weightNorm = (TH2F *)hCosThetaCS_bosonMass->Clone();
    hCosThetaCS_bosonMass_weightNorm->SetNameTitle("hCosThetaCS_bosonMass_weightNorm", "hCosThetaCS_bosonMass_weightNorm");
    hCosThetaCS_bosonMass_weightNorm->Scale(1./myWeightScale);
    
    TH3F *hCosTheta_Mass_rap_weightNorm = (TH3F *)hCosTheta_Mass_rap->Clone();
    hCosTheta_Mass_rap_weightNorm->SetNameTitle("hCosTheta_Mass_rap_weightNorm", "hCosTheta_Mass_rap_weightNorm");
    hCosTheta_Mass_rap_weightNorm->Scale(1./myWeightScale);
    
    TH1F *hcos2thetaCS_weightNorm = (TH1F *)hcos2thetaCS->Clone();
    hcos2thetaCS_weightNorm->SetNameTitle("hcos2thetaCS_weightNorm", "cos^{2}(#theta*)");
    hcos2thetaCS_weightNorm->Scale(1./myWeightScale);

    TH1F *hsin2thetaCS_weightNorm = (TH1F *)hsin2thetaCS->Clone();
    hsin2thetaCS_weightNorm->SetNameTitle("hsin2thetaCS_weightNorm", "sin^{2}(#theta*)");
    hsin2thetaCS_weightNorm->Scale(1./myWeightScale);

    TH1F *hsin4thetaCS_weightNorm = (TH1F *)hsin4thetaCS->Clone();
    hsin4thetaCS_weightNorm->SetNameTitle("hsin4thetaCS_weightNorm", "sin^{4}(#theta*)");
    hsin4thetaCS_weightNorm->Scale(1./myWeightScale);    
    
    TH1F *hsin2theta_tp_weightNorm = (TH1F *)hsin2theta_tp->Clone();
    hsin2theta_tp_weightNorm->SetNameTitle("hsin2theta_tp_weightNorm", "sin^{2}(#theta*) like cmssw");
    hsin2theta_tp_weightNorm->Scale(1./myWeightScale);
    
    TH1F *hmassGenZp_SelCSRap_weight = (TH1F *)hmassGenZp_SelCSRap->Clone();
    hmassGenZp_SelCSRap_weight->SetNameTitle("hmassGenZp_SelCSRap_weight", "hmassGenZp_SelCSRap_weight");
    hmassGenZp_SelCSRap_weight->Scale(1./myWeightScale);
    
    fout->mkdir("myFirstFolder");
//    fout->mkdir("mySecondFolder");
    fout->cd("myFirstFolder");
    hnGenPart->Write();
    hGenPart_pdgId->Write();
    hGenTau_pt->Write();
    hmassGenZp->Write();
    hmassGenZp_weight->Write();
    hmassGenZp_weightNorm->Write();
    hmassLheZp->Write();
    hmassLheZp_weight->Write();
    hmassLheZp_weightNorm->Write();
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
    
    hCosThetaCS_weightNorm->Write();
    hCosThetaCS_bosonPt_weightNorm->Write();
    hCosThetaCS_bosonMass_weightNorm->Write();
    hCosTheta_Mass_rap_weightNorm->Write();
    
    hcos2thetaCS->Write();
    hsin2thetaCS->Write();
    hsin4thetaCS->Write();
    hsin2theta_tp->Write();
    hcos2thetaCS_weightNorm->Write();
    hsin2thetaCS_weightNorm->Write();
    hsin4thetaCS_weightNorm->Write();
    hsin2theta_tp_weightNorm->Write();
    
    hmassGenZp_SelCSRap->Write();
    hmassGenZp_SelCSRap_weight->Write();
    
//    fout->cd("mySecondFolder");
//    hnMuon->Write();
    fout->Close();
}
