// ************************************** //
// July 15, 2019
// some current notes:
// - set up as means of using StCentMaker to provide other classes with centrality information
//

//#ifndef __CINT__
#include "TSystem.h"
#include "TFile.h"
#include "TROOT.h"
#include <iostream>
//#include "StRefMultCorr/CentralityMaker.h"
//#include "StRefMultCorr/StRefMultCorr.h"



// basic STAR classes
class StMemStat;
class StMaker;
class StChain;
class StPicoDstMaker;
class StPicoDst;
class StPicoEvent;
////class StRefMultCorr;
class StMyAnalysisMaker;

// my jet-framework STAR classes
class StJetFrameworkPicoBase;

// library and macro loading function
void LoadLibs();
void LoadMacros();

// data parameters
Int_t RunYear = 14;
// kFALSE when submitting jobs, kTRUE for tests
//bool doTEST = kTRUE; // FIXME double check before submitting!
bool dopp = kFALSE;   // FIXME kTRUE for pp data

Double_t ZVtxMin = -30.0;
Double_t ZVtxMax = 30.0;

double dcacut = 3.0;

// constants
const double pi = 1.0 * TMath::Pi();

StChain *chain;


#include <ctime> // Pro měření času


void RunHeavyIonOverlayAngularities(const Char_t *inputFile = "",
                                    // char *mcfilename = "/gpfs01/star/pwg/droy1/STAR-Workspace/D0Analysis/AuAuSimFramework/Test3.list",
                                    char *mcfilename = "./lists/test2014.list",
                                    const Char_t *outputFile = "test", Int_t nEvents = 200000, bool doTEST = kTRUE) ///Zmenit to v xml!!!!
{
   // if (nEvents > 100)
        //nEvents = 3;

    TString out = outputFile;
    out += "_jets.root";

    TFile *outFile = new TFile(out.Data(), "RECREATE");
    outFile->Close();

    // run enumerators
    enum RunType_t
    {
        mJobSubmission = 0, // 0th spot - default unless set
        mRun07 = 7,
        mRun08 = 8,
        mRun09 = 9,
        mRun10 = 10,
        mRun11 = 11,
        mRun12 = 12,
        mRun13 = 13,
        mRun14 = 14,
        mRun15 = 15,
        mRun16 = 16,
        mRun17 = 17,
        mRun18 = 18
    };

    // set up Jet enumerators:
    // jet type
    enum EJetType_t
    {
        kFullJet, // tracks + clusters
        kChargedJet,
        kNeutralJet
    };
    // jet algorithm
    enum EJetAlgo_t
    {
        kt_algorithm = 0,     // background jets
        antikt_algorithm = 1, // signal jets
        cambridge_algorithm = 2,
        genkt_algorithm = 3,
        cambridge_for_passive_algorithm = 11,
        genkt_for_passive_algorithm = 13,
        plugin_algorithm = 99,
        undefined_jet_algorithm = 999
    };

    // jet recombination scheme
    enum ERecoScheme_t
    {
        E_scheme = 0,
        pt_scheme = 1,
        pt2_scheme = 2,
        Et_scheme = 3,
        Et2_scheme = 4,
        BIpt_scheme = 5,
        BIpt2_scheme = 6,
        WTA_pt_scheme = 7,
        WTA_modp_scheme = 8,
        external_scheme = 99
    };

    // jet shape jet type
    enum EJetShapeJetType_t
    {
        kInclusiveJets,
        kLeadingJets,
        kSubLeadingJets
    };

    // Load necessary libraries and macros
    LoadLibs();
    LoadMacros();
    
    enum ParticleMass{
       PION_PLUS = 1,
       GAMMA = 2,
       D0 = 3    
    };

  


    // =============================================================================== //

    // input file for tests (based on Run) - updated for new Runs as needed
    if ((RunYear == mRun12) && doTEST)
        inputFile = "Run12.list";
    if ((RunYear == mRun14) && doTEST)
    {
        //inputFile = "lists/testPicoDsts2014.list";
        inputFile = "lists/test_pico_2014.list";
        //inputFile = "lists/Run2014LowMid_comp.list";
        
    }
    if ((RunYear == mRun16) && doTEST)
        inputFile = "lists/testPicoDsts2016.list";
    if ((RunYear == mRun17) && doTEST && dopp)
        inputFile = "filelist_pp2017.list";
    std::cout << "inputFileName = " << inputFile << std::endl;

 
    // jet type flags
    Int_t fJetType;
    if (RunYear == mRun12)
        fJetType = kFullJet;
    if (RunYear == mRun14)
        fJetType = kFullJet; // kChargedJet;
    if (RunYear == mRun16)
        fJetType = kFullJet; // kChargedJet;
    if (RunYear == mRun17)
        fJetType = kFullJet;


    // update settings for new centrality definitions - certain productions had settings for z-vertex < 30 when calculating centrality definitions, etc..


    // =============================================================================== //
 
    // create chain
    StChain *chain = new StChain();

    StRefMultCorr* grefmultCorrUtil = new StRefMultCorr("grefmult", "Run14_AuAu200_VpdMB5", "P16id");

    // create the picoMaker maker
 
    StPicoDstMaker *picoMaker = new StPicoDstMaker(2, inputFile, "picoDst");
    picoMaker->setVtxMode((int)(StPicoDstMaker::PicoVtxMode::VpdOrDefault));
    // picoMaker->setVtxMode((int)(StPicoDstMaker::PicoVtxMode::Default));

   StMessMgr *msg = StMessMgr::Instance();
   msg->SwitchOff("Could not make BEMC detector");
   St_db_Maker *dbMaker = new St_db_Maker("db","MySQL:StarDb","$STAR/StarDb","StarDb");

   StEmcADCtoEMaker *adc = new StEmcADCtoEMaker();


    StHIOverlayAngularities *HIOverlayMaker = new StHIOverlayAngularities("StHIOverlayAngularities", picoMaker, out.Data(), mcfilename, grefmultCorrUtil);
    
    //Event cuts
    HIOverlayMaker->SetEventZVtxRange(-6, 6); //z vertex cut
    HIOverlayMaker->SetEventRVtxMaxCut(2); // sqrt(v_x^2 + v_y^2) cut
    HIOverlayMaker->SetEventVtxVpdVzMaxCut(3); // |V_z - V_vpd| cut
    std::set<int>* triggers = new std::set<int>();
	    triggers->insert(450005);
	    triggers->insert(450015);
	    triggers->insert(450025);
	    triggers->insert(450050);
	    triggers->insert(450060);
    HIOverlayMaker->SetEventTriggers(*triggers);
    HIOverlayMaker->SetNumberOfEventsToOverLay(1);
    
    //MC D0 meson
    HIOverlayMaker->SetMinMcPtD0(1);
    HIOverlayMaker->SetMcAbsEtaD0(-1); //-1 == no cut
    HIOverlayMaker->SetMcD0Mass(1.86484); //D0 = 1.86484, GAMMA = 0, PION_PLUS = 0.13957

    HIOverlayMaker->SetMcNeutralPart(0);
    
    //Jet constituent cuts
    //---------------------------------------
    //Charged tracks
    HIOverlayMaker->SetUsePrimaryTracks(kFALSE); //Primary/global tracks
    HIOverlayMaker->SetMinJetTrackPt(0.2); //Min pT
    HIOverlayMaker->SetMaxJetTrackPt(30.0);  //Max pT
    HIOverlayMaker->SetJetTrackEtaRange(-1,1); //Eta range
    HIOverlayMaker->SetChargedPart(0.13957); //D0 = 1.86484, GAMMA = 0, PION_PLUS = 0.13957
    HIOverlayMaker->SetMcChargedPart(0.13957); //D0 = 1.86484, GAMMA = 0, PION_PLUS = 0.13957
    HIOverlayMaker->SetJetTracknHitsFit(15); //=>
    HIOverlayMaker->SetJetTracknHitsRatio(0.52); //=>
    HIOverlayMaker->SetJetTrackDCAcut(3.0); // <= cm

    //Towers
    HIOverlayMaker->SetMinJetTowerET(0.2); 
    HIOverlayMaker->SetNeutralPart(0); //D0 = 1.86484, GAMMA = 0, PION_PLUS = 0.13957
    
    //Hadronic correction
    HIOverlayMaker->SetHadronicCorrFrac(1.0); // fractional hadronic correction
    HIOverlayMaker->SetHadrCorrTrackDCAZcut(3.0); // <= cm
    HIOverlayMaker->SetHadronicCorrMass(0.13957); //D0 = 1.86484, GAMMA = 0, PION_PLUS = 0.13957
    //Global/Primary, Pt, eta, nHitsFit, nHitsRato are same as for charged tracks
    //---------------------------------------
    //Jet cuts
    HIOverlayMaker->SetMinJetArea(-1); // minimum jet area
    ////HIOverlayMaker->SetJetPhiRange(0, 2.0 * pi); //not used
    HIOverlayMaker->SetJetNeutralPtFraction(0.95);
    HIOverlayMaker->SetJetRad(0.4);        // jet radius
    HIOverlayMaker->SetJetType(kFullJet); // jetType: kFullJet, kChargedJet, kNeutralJet
    HIOverlayMaker->SetJetAlgo(antikt_algorithm); // jetAlgo
    HIOverlayMaker->SetRecombScheme(E_scheme);    // recombination scheme
    HIOverlayMaker->SetMinJetPt(0.0);             // 15.0 signal jets
    HIOverlayMaker->SetGhostArea(0.01);                                          // ghost area (Changes: 0.005)
    HIOverlayMaker->SetJetEtaRange(-0.6, 0.6);                                    // fiducial eta acceptance
    HIOverlayMaker->SetPrintLevel(0); 
    HIOverlayMaker->DoTrackingEfficiency(1.);

   //Strategy for jet background subtraction
   HIOverlayMaker->SetBgSubtraction(2); //0 - Area based, 1 - ICS, 2 - jet shape

   //Set alphas and massive for background
   HIOverlayMaker->SetIBSMass(true);
   HIOverlayMaker->SetIBSAlpha1(0);
   HIOverlayMaker->SetIBSAlpha2(0);
   HIOverlayMaker->SetPhiBgModulation(true);


    // initialize chain
    chain->Init();
    std::cout << "chain->Init();" << std::endl;
    int total = picoMaker->chain()->GetEntries();
    std::cout << " Total entries = " << total << std::endl;

    ////nEvents = TMath::Min(total, nEvents);
    std::cout << " Actual entries = " << nEvents << std::endl;
    
    std::time_t start_time = std::time(NULL);


    for (Int_t i = 0; i < nEvents; i++)
    {
        if (doTEST)
        {
        /*
            if (i % 100 == 0)
            {
                std::cout << "****************************************** " << std::endl;
                std::cout << "Working on eventNumber " << i << std::endl;
            }*/
               if(i%200!=0) progres(i,nEvents, start_time);
        }
        else
        {
            if (i % 500 == 0)
            {
                // std::cout << "****************************************** " << std::endl;
                std::cout << "Working on eventNumber " << i << std::endl;
            }
        }

        // std::cout << "Working on eventNumber " << i << std::endl;

        chain->Clear();
        int iret = chain->Make(i);
        if (iret)
        {
            std::cout << "Bad return code!" << iret << std::endl;
            break;
        }

        total++;
    }
       if(doTEST &&nEntries%200!=0) progres(nEvents,nEvents);
    std::cout << std::endl;
    std::cout << "****************************************** " << std::endl;
    std::cout << "Work done... now its time to close up shop!" << std::endl;
    std::cout << "****************************************** " << std::endl;
    chain->Finish();
    std::cout << "****************************************** " << std::endl;
    std::cout << "total number of events  " << nEvents << std::endl;
    std::cout << "****************************************** " << std::endl;

    delete chain;

    // close output file if open
    if (outFile->IsOpen())
        outFile->Close();

    // StMemStat::PrintMem("load StChain");
}

void LoadLibs()
{
    // load fastjet libraries 3.x
    // gSystem->Load("libCGAL"); - not installed
    gSystem->Load("/gpfs01/star/pwg/lomicond/Ondrej/Jets/Alex_install/install/fastjet-install/lib/libfastjet");
    gSystem->Load("/gpfs01/star/pwg/lomicond/Ondrej/Jets/Alex_install/install/fastjet-install/lib/libsiscone");
    gSystem->Load("/gpfs01/star/pwg/lomicond/Ondrej/Jets/Alex_install/install/fastjet-install/lib/libsiscone_spherical");
    gSystem->Load("/gpfs01/star/pwg/lomicond/Ondrej/Jets/Alex_install/install/fastjet-install/lib/libfastjetplugins");
    gSystem->Load("/gpfs01/star/pwg/lomicond/Ondrej/Jets/Alex_install/install/fastjet-install/lib/libfastjettools");
    gSystem->Load("/gpfs01/star/pwg/lomicond/Ondrej/Jets/Alex_install/install/fastjet-install/lib/libfastjetcontribfragile");

    // add include path to use its functionality
    //gSystem->AddIncludePath("-I/gpfs01/star/pwg/lomicond/Ondrej/Jets/Alex_install/install/fastjet-install/include");

    // load the system libraries - these were defaults
    gROOT->LoadMacro("$STAR/StRoot/StMuDSTMaker/COMMON/macros/loadSharedLibraries.C");
    loadSharedLibraries();

    // these are needed for new / additional classes
    gSystem->Load("libStPicoEvent");
    gSystem->Load("libStPicoDstMaker");

gSystem->Load("libStPicoEvent");
  gSystem->Load("libStPicoDstMaker");

  gSystem->Load("St_db_Maker");
  gSystem->Load("StDaqLib");
  
    gSystem->Load("StEmcRawMaker");
  gSystem->Load("StEmcADCtoEMaker");
  gSystem->Load("StEpcMaker");
  gSystem->Load("StTriggerUtilities");
 // gSystem->Load("StRefMultCorr"); //
//gSystem->Load("StPicoCutsBase");
  gSystem->Load("StBTofUtil");
 // gSystem->Load("StPicoD0EventMaker");
  //gSystem->Load("StPicoHFMaker");
 // gSystem->Load("StPicoCuts");
  gSystem->Load("StTpcDb");
  gSystem->Load("StDbUtilities");
  gSystem->Load("Sti");
  gSystem->Load("StiUtilities");
  gSystem->Load("StSsdDbMaker");
  gSystem->Load("StSvtDbMaker");
  gSystem->Load("StiMaker");
  gSystem->Load("StDbBroker");
  gSystem->Load("libgeometry_Tables"); //rember, order of loading makers matters
  //gSystem->Load("StPicoD0AnaMaker");

    // my libraries
    gSystem->Load("StRefMultCorr");
    gSystem->Load("StMyAnalysisMaker");

    gSystem->ListLibraries();
}

void LoadMacros()
{
}

void progres(double citatel, double jmenovatel, std::time_t start_time){
      int Ndilky=50;
      int proc=floor(citatel/jmenovatel*Ndilky);
      
      
       std::time_t now = std::time(NULL);
    double elapsed_seconds = difftime(now, start_time);
    double estimated_total_time = (elapsed_seconds / citatel) * jmenovatel;
    int remaining_time = static_cast<int>(estimated_total_time - elapsed_seconds);
      
         // Převod zbývajícího času na minuty a sekundy
    int hours = remaining_time / 3600;
    int minutes = (remaining_time / 60) % 60;
    int seconds = remaining_time % 60;
      
      cout << "\r"<< flush;
      cout << "  │" << flush;
      for (int i=1; i<=proc; i++){
      cout <<"█"<<flush; 
      }
      for (int j=proc+1; j<=Ndilky;j++){
      cout <<  "░"<<flush;
      }
      cout << "│ " << flush;
    if (citatel != jmenovatel) {
        cout << Form("Completed: %.2f%% | Remaining: %02d:%02d:%02d", citatel / jmenovatel * 100.,hours, minutes, seconds) << flush;
    } else {
        cout << Form("\033[1;32m Completed: %.2f%% \033[0m", citatel / jmenovatel * 100.) << "\033[1;32m%\033[0m" << endl;
    }
      return;
    }
