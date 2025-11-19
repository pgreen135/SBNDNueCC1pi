#include "../include/SelectionDriver.h"

#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>

#include <TChain.h>
#include <TFile.h>
#include <TTree.h>
#include <TCanvas.h>

#include "../include/EventContainer.h"
#include "../include/Selection.h"
#include "../include/StackedHistTool.h"

// Constructor
SelectionDriver::SelectionDriver(): _utility() {
	std::cout << "Initialising Selection Driver Class" << std::endl;
}

// Run Toy selection on all samples
void SelectionDriver::runToySelection() {

    //std::vector<std::string> filename_list = {filename_data};
    //std::vector<double> normalisation_weight_list = {normalisation_weight_data};
    //std::vector<Utility::FileTypeEnums> file_type_list = {Utility::kData};

    std::vector<std::string> filename_list = {filename_ccnue_overlay, filename_standard_overlay, filename_intime_cosmics}; //, filename_data};
    std::vector<double> normalisation_weight_list = {normalisation_weight_ccnue_overlay, normalisation_weight_standard_overlay, normalisation_weight_intime_cosmics}; //, normalisation_weight_data};
    std::vector<Utility::FileTypeEnums> file_type_list = {Utility::kCCNue, Utility::kMC, Utility::kMC}; //, Utility::kData};

    // construct classes
    Selection _selection(_utility);

    // construct stacks
	  StackedHistTool _histStack_single_bin("", "", 1, 0, 1, _utility);
    StackedHistTool _histStack_single_bin_interaction_modes("", "", 1, 0, 1, _utility, "Interaction");
    StackedHistTool _histStack_single_bin_classifications_all("", "", 1, 0, 1, _utility);
    StackedHistTool _histStack_nu_score("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_fmatch_time("", "", 100, -5, 5, _utility);
    StackedHistTool _histStack_fmatch_score("", "", 50, 0, 50, _utility);
    StackedHistTool _histStack_opt0_time("", "", 100, -5, 5, _utility);
    
    Double_t bin_edges_opt0_score[18] = {0, 1, 2, 5, 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000};
    StackedHistTool _histStack_opt0_score("", "", 17, bin_edges_opt0_score, _utility);
    
    StackedHistTool _histStack_n_tracks("", "", 6, 0, 6, _utility);
    StackedHistTool _histStack_n_showers("", "", 6, 0, 6, _utility);
    StackedHistTool _histStack_primary_track_length("", "", 60, 0, 300, _utility);
    StackedHistTool _histStack_primary_track_distance("", "", 50, 0, 50, _utility);
    StackedHistTool _histStack_primary_track_bestplane("", "", 5, 0, 5, _utility);
    StackedHistTool _histStack_primary_track_chi2pid_2_muon("", "", 50, 0, 100, _utility);
    StackedHistTool _histStack_primary_track_chi2pid_2_proton("", "", 50, 0, 100, _utility);
    StackedHistTool _histStack_primary_track_chi2pid_2_pion("", "", 50, 0, 100, _utility);
    StackedHistTool _histStack_primary_shower_energy("", "", 40, 0, 2, _utility);
    StackedHistTool _histStack_primary_shower_dEdx("", "", 50, 0, 10, _utility);
    StackedHistTool _histStack_primary_shower_conversion_gap("", "", 50, 0, 50, _utility);
    StackedHistTool _histStack_primary_shower_open_angle("", "", 50, 0, 1, _utility);
    StackedHistTool _histStack_primary_razzled_muonScore("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_primary_razzled_protonScore("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_primary_razzled_pionScore("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_primary_razzled_electronScore("", "", 40, 0, 1.0001, _utility);
    StackedHistTool _histStack_primary_razzled_photonScore("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_secondary_razzled_electronScore("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_secondary_razzled_photonScore("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_secondary_shower_energy("", "", 20, 0, 1, _utility);
    StackedHistTool _histStack_n_pion_tracks("", "", 6, 0, 6, _utility);
    StackedHistTool _histStack_candidate_opening_angle("", "", 36, 0, 180, _utility);      

    // signal event counter
    double nTrueSignal = 0;
    double nTrueSignalPassing = 0;

    // signal breakdown counters
    double nTrueSignal_0p = 0;
    double nTrueSignal_1p = 0;
    double nTrueSignal_Np = 0;

    // passing event counters
    float nPassingEvents = 0;
    float nPassingSlices = 0;
    float nPassingSignal = 0;
    float nPassingData = 0;

    // driver loop
	  for (unsigned int fileIdx = 0; fileIdx < filename_list.size(); fileIdx++) {

      std::cout << "Processing sample " << filename_list[fileIdx] << std::endl;

      // read files in this sample
      TChain *chain = new TChain("recTree");
      chain->Add(filename_list[fileIdx].c_str());

      // filelist way
      /*
      std::ifstream infile(filename_list[fileIdx]);
      std::string line;
      int file_counter = 0;
      while (std::getline(infile, line)) {
        //if (file_counter >= 10) break;
        //std::cout << "Adding file: " << line << std::endl;
        chain->Add(line.c_str());
        file_counter++;
      }
      */
        
      // initialise event container
	  	EventContainer _event(chain, _utility);

        // loop through events
	  	int n_entries = chain->GetEntries();
	  	std::cout << "Number events: " << n_entries << std::endl;

        for (int e = 0; e < n_entries; e++) {
        //for (int e = 0; e < 1000; e++) {
            
            chain->GetEntry(e);

            if ( (e != 0) && (n_entries >= 10) &&  (e % (n_entries/10) == 0) ) {
                std::cout << Form("%i0%% Completed...\n", e / (n_entries/10));
            }

            bool passSelection = _selection.ApplyToySelection(_event, file_type_list[fileIdx]);

            // filter samples to account for signal enhanced samples
            if (file_type_list[fileIdx] == Utility::kCCNue || file_type_list[fileIdx] == Utility::kMC) {
              bool has_nue = false;
              for (int nuIdx = 0; nuIdx < _event.nu_length; nuIdx++) {
                  if (_event.classificationNeutrino[nuIdx] == Utility::kCCNue1piXp || 
                      _event.classificationNeutrino[nuIdx] == Utility::kCCNueNpi ||
                      _event.classificationNeutrino[nuIdx] == Utility::kCCNuepi0 ||
                      _event.classificationNeutrino[nuIdx] == Utility::kCCNueNp0pi ||
                      _event.classificationNeutrino[nuIdx] == Utility::kCCNueOther) {
                    has_nue = true;
                    break;
                  }
              }
              if (file_type_list[fileIdx] == Utility::kCCNue && !has_nue) {
                continue;
              }
              if (file_type_list[fileIdx] == Utility::kMC && has_nue) continue;
            }

            // increment true signal events counter
            for (int nuIdx = 0; nuIdx < _event.nu_length; nuIdx++) {            

                if (_event.classificationNeutrino[nuIdx] == Utility::kCCNue1piXp ) {
                  nTrueSignal+=normalisation_weight_list[fileIdx];
                  _histStack_single_bin_interaction_modes.Fill(_event.interactionModeNeutrino[nuIdx], 0.5, normalisation_weight_list[fileIdx]);
                }
            }

            // sample size testing (for Mateus)
            // all true neutrinos breakdown by classification
            for (int nuIdx = 0; nuIdx < _event.nu_length; nuIdx++) {      
              _histStack_single_bin_classifications_all.Fill(_event.classificationNeutrino[nuIdx], 0.5, normalisation_weight_list[fileIdx]);
            }

            // true signal protons breakdown (for Nicola)
            for (int nuIdx = 0; nuIdx < _event.nu_length; nuIdx++) {

              // skip if not signal
              if (_event.classificationNeutrino[nuIdx] != Utility::kCCNue1piXp) continue;             

              // count protons above threshold             
              int nProtons = 0;            
              for (int prim = _event.nu_prim_idx[nuIdx]; prim < _event.nu_prim_idx[nuIdx] + _event.nu_prim_length[nuIdx]; prim++) {                 
                  if (_event.nu_prim_pdg[prim] == 2212 && (_event.nu_prim_genE[prim] - _utility.kProtonMass) > 0.04) nProtons++;            // 40 MeV KE threshold                  
              }

              // increment counters
              if (nProtons == 0) nTrueSignal_0p += normalisation_weight_list[fileIdx];
              else if (nProtons == 1) nTrueSignal_1p += normalisation_weight_list[fileIdx];
              else nTrueSignal_Np += normalisation_weight_list[fileIdx];
            }

            if (!passSelection) continue;

            // increment true passing signal events counter and fill interaction mode breakdown
            for (int nuIdx = 0; nuIdx < _event.nu_length; nuIdx++) {
                if (_event.classificationNeutrino[nuIdx] == Utility::kCCNue1piXp ) {
                  nTrueSignalPassing+=normalisation_weight_list[fileIdx];
                  //_histStack_single_bin_interaction_modes.Fill(_event.interactionModeNeutrino[nuIdx], 0.5, normalisation_weight_list[fileIdx]);
                }
            }

            if (file_type_list[fileIdx] != Utility::kData) {
              nPassingEvents += normalisation_weight_list[fileIdx];
              nPassingSlices += _event.nSelectedSlices * normalisation_weight_list[fileIdx];
            }

            // fill histogram(s), by-slice
            for (int slc = 0; slc < _event.slc_length; slc++) {

                if (!_event.selectedSlice[slc]) continue;

                if (_event.classificationSlice[slc] == Utility::kCCNue1piXp ) nPassingSignal += normalisation_weight_list[fileIdx];

                if (_event.classificationSlice[slc] == Utility::kBeamOn) {
                    nPassingData++; 
                }

                // fill single bin
                _histStack_single_bin.Fill(_event.classificationSlice[slc], 0.5, normalisation_weight_list[fileIdx]);

                // fill per-slice histograms
                _histStack_nu_score.Fill(_event.classificationSlice[slc], _event.slc_nu_score[slc], normalisation_weight_list[fileIdx]);
                _histStack_fmatch_time.Fill(_event.classificationSlice[slc], _event.slc_fmatch_time[slc], normalisation_weight_list[fileIdx]);
                _histStack_fmatch_score.Fill(_event.classificationSlice[slc], _event.slc_fmatch_score[slc], normalisation_weight_list[fileIdx]);
                _histStack_opt0_time.Fill(_event.classificationSlice[slc], _event.slc_opt0_time[slc], normalisation_weight_list[fileIdx]);
                _histStack_opt0_score.Fill(_event.classificationSlice[slc], _event.slc_opt0_score[slc], normalisation_weight_list[fileIdx]);

                // fill primary track and shower histograms
                _histStack_n_tracks.Fill(_event.classificationSlice[slc], _event.slc_derived_nTracks[slc], normalisation_weight_list[fileIdx]);
                _histStack_n_showers.Fill(_event.classificationSlice[slc], _event.slc_derived_nShowers[slc], normalisation_weight_list[fileIdx]);
                //_histStack_n_showers.Fill(_event.classificationSlice[slc], _event.slc_derived_nShowersAboveThreshold[slc], normalisation_weight_list[fileIdx]);
                
                _histStack_primary_track_length.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_trk_len[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_track_distance.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_trk_distance[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_track_bestplane.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_trk_bestplane[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_track_chi2pid_2_muon.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_trk_chi2pid_0_muon[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_track_chi2pid_2_proton.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_trk_chi2pid_0_proton[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_track_chi2pid_2_pion.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_trk_chi2pid_0_pion[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                
                _histStack_primary_shower_energy.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_shw_bestplane_energy[_event.slc_derived_primaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_shower_dEdx.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_shw_bestplane_dEdx[_event.slc_derived_primaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_shower_conversion_gap.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_shw_conversion_gap[_event.slc_derived_primaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_shower_open_angle.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_shw_open_angle[_event.slc_derived_primaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                
                _histStack_primary_razzled_electronScore.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_razzled_electronScore[_event.slc_derived_primaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_razzled_photonScore.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_razzled_photonScore[_event.slc_derived_primaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_razzled_muonScore.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_razzled_muonScore[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_razzled_protonScore.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_razzled_protonScore[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                _histStack_primary_razzled_pionScore.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_razzled_pionScore[_event.slc_derived_primaryTrackID[slc]], normalisation_weight_list[fileIdx]);
                
                // fill secondary shower histograms
                if (_event.slc_derived_secondaryShowerID[slc] != -1) { //&& _event.slc_reco_pfp_shw_bestplane_energy[_event.slc_derived_secondaryShowerID[slc]] > 0.1) {
                    _histStack_secondary_razzled_electronScore.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_razzled_electronScore[_event.slc_derived_secondaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                    _histStack_secondary_razzled_photonScore.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_razzled_photonScore[_event.slc_derived_secondaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                    _histStack_secondary_shower_energy.Fill(_event.classificationSlice[slc], _event.slc_reco_pfp_shw_bestplane_energy[_event.slc_derived_secondaryShowerID[slc]], normalisation_weight_list[fileIdx]);
                }

                _histStack_n_pion_tracks.Fill(_event.classificationSlice[slc], _event.slc_derived_nPionLikeTracks[slc], normalisation_weight_list[fileIdx]);

                _histStack_candidate_opening_angle.Fill(_event.classificationSlice[slc], _event.slc_derived_candidateOpeningAngle[slc], normalisation_weight_list[fileIdx]);

            }
    
        }  // loop over events

        // clean up
        delete chain;

    } // loop over files

    std::cout << "Finished processing files" << std::endl;

    std::cout << "Initial True Signal Neutrinos: " << nTrueSignal << std::endl;
    
    std::cout << "Number Passing Events: " << nPassingEvents << std::endl;
    std::cout << "Number Passing Slices: " << nPassingSlices << std::endl;

    // print event integrals
	  _histStack_single_bin.PrintEventIntegrals();

    std::cout << "Efficiency [by slice]: " << ((float)nPassingSignal / (float)nTrueSignal)*100 << "%" << std::endl;
    std::cout << "Efficiency [by nu truth]: " << ((float)nTrueSignalPassing / (float)nTrueSignal)*100 << "%" << std::endl;
    std::cout << "Purity: " << ((float)nPassingSignal / (float)nPassingSlices)*100 << "%" << std::endl;

    // print interaction modes
    std::cout << "Signal interaction mode breakdown, unselected:" << std::endl;
    _histStack_single_bin_interaction_modes.PrintEventIntegrals();

    // print classifications (all neutrinos)
    std::cout << "Classifications all neutrinos, unselected:" << std::endl;
    _histStack_single_bin_classifications_all.PrintEventIntegrals();

    // print data passing events
    std::cout << "Number of Data Passing Slices: " << nPassingData << std::endl;

    // print protons breakdown
    std::cout << "True Nue CC 1pi0p: " << nTrueSignal_0p << std::endl;
    std::cout << "True Nue CC 1pi1p: " << nTrueSignal_1p << std::endl;
    std::cout << "True Nue CC 1piNp (N > 1): " << nTrueSignal_Np << std::endl;

    TCanvas *c1 = new TCanvas("c1", "c1", 1080, 1080);
  	_histStack_single_bin.DrawStack(c1, Utility::kSingleBin);
  	c1->Print("plots/plot_single_bin.root");

    TCanvas *c1a = new TCanvas("c1a", "c1a", 1080, 1080);
  	_histStack_single_bin_interaction_modes.DrawStack(c1a, Utility::kSingleBin);
  	c1a->Print("plots/plot_single_bin_interaction_modes.root");

    TCanvas *c1b = new TCanvas("c1b", "c1b", 1080, 1080);
  	_histStack_single_bin_classifications_all.DrawStack(c1b, Utility::kSingleBin);
  	c1b->Print("plots/plot_single_bin_classifications_all.root");

    TCanvas *c2 = new TCanvas("c2", "c2", 1080, 1080);
  	_histStack_nu_score.DrawStack(c2, Utility::kNuScore);
  	c2->Print("plots/plot_nu_score.root");

    TCanvas *c3 = new TCanvas("c3", "c3", 1080, 1080);
  	_histStack_fmatch_time.DrawStack(c3, Utility::kFMatchTime);
  	c3->Print("plots/plot_fmatch_time.root");

    TCanvas *c4 = new TCanvas("c4", "c4", 1080, 1080);
  	_histStack_fmatch_score.DrawStack(c4, Utility::kFMatchScore);
  	c4->Print("plots/plot_fmatch_score.root");

    TCanvas *c5 = new TCanvas("c5", "c5", 1080, 1080);
  	_histStack_opt0_time.DrawStack(c5, Utility::kOpt0Time);
  	c5->Print("plots/plot_opt0_time.root");

    TCanvas *c6 = new TCanvas("c6", "c6", 1080, 1080);
  	_histStack_opt0_score.DrawStack(c6, Utility::kOpt0Score);
  	c6->Print("plots/plot_opt0_score.root");

    TCanvas *c7 = new TCanvas("c7", "c7", 1080, 1080);
  	_histStack_n_tracks.DrawStack(c7, Utility::kNTracks);
  	c7->Print("plots/plot_n_tracks.root");

    TCanvas *c8 = new TCanvas("c8", "c8", 1080, 1080);
  	_histStack_n_showers.DrawStack(c8, Utility::kNShowers);
  	c8->Print("plots/plot_n_showers.root");

    TCanvas *c9 = new TCanvas("c9", "c9", 1080, 1080);
  	_histStack_primary_track_length.DrawStack(c9, Utility::kPrimaryTrackLength);
    c9->Print("plots/plot_primary_track_length.root");

    TCanvas *c9a = new TCanvas("c9a", "c9a", 1080, 1080);
  	_histStack_primary_track_distance.DrawStack(c9a, Utility::kPrimaryTrackDistance);
    c9a->Print("plots/plot_primary_track_distance.root");

    TCanvas *c9b = new TCanvas("c9b", "c9b", 1080, 1080);
  	_histStack_primary_track_bestplane.DrawStack(c9b, Utility::kPrimaryTrackBestPlane);
    c9b->Print("plots/plot_primary_track_bestplane.root");
    
    TCanvas *c9c = new TCanvas("c9c", "c9c", 1080, 1080);
  	_histStack_primary_track_chi2pid_2_muon.DrawStack(c9c, Utility::kPrimaryTrackChi2Pid2Muon);
    c9c->Print("plots/plot_primary_track_chi2pid_0_muon.root");
    
    TCanvas *c9d = new TCanvas("c9d", "c9d", 1080, 1080);
  	_histStack_primary_track_chi2pid_2_proton.DrawStack(c9d, Utility::kPrimaryTrackChi2Pid2Proton);
    c9d->Print("plots/plot_primary_track_chi2pid_0_proton.root");
    
    TCanvas *c9e = new TCanvas("c9e", "c9e", 1080, 1080);
  	_histStack_primary_track_chi2pid_2_pion.DrawStack(c9e, Utility::kPrimaryTrackChi2Pid2Pion);
    c9e->Print("plots/plot_primary_track_chi2pid_0_pion.root");

    TCanvas *c10 = new TCanvas("c10", "c10", 1080, 1080);
  	_histStack_primary_shower_energy.DrawStack(c10, Utility::kPrimaryShowerEnergy);
    c10->Print("plots/plot_primary_shower_energy.root");

    TCanvas *c11 = new TCanvas("c11", "c11", 1080, 1080);
  	_histStack_primary_shower_dEdx.DrawStack(c11, Utility::kPrimaryShowerdEdx);
    c11->Print("plots/plot_primary_shower_dEdx.root");

    TCanvas *c12 = new TCanvas("c12", "c12", 1080, 1080);
  	_histStack_primary_shower_conversion_gap.DrawStack(c12, Utility::kPrimaryShowerConversionGap);
    c12->Print("plots/plot_primary_shower_conversion_gap.root");

    TCanvas *c13 = new TCanvas("c13", "c13", 1080, 1080);
  	_histStack_primary_shower_open_angle.DrawStack(c13, Utility::kPrimaryShowerOpenAngle);
    c13->Print("plots/plot_primary_shower_open_angle.root");

    TCanvas *c14 = new TCanvas("c14", "c14", 1080, 1080);
  	_histStack_primary_razzled_muonScore.DrawStack(c14, Utility::kPrimaryRazzledMuonScore);
    c14->Print("plots/plot_primary_razzled_muonScore.root");

    TCanvas *c15 = new TCanvas("c15", "c15", 1080, 1080);
  	_histStack_primary_razzled_protonScore.DrawStack(c15, Utility::kPrimaryRazzledProtonScore);
    c15->Print("plots/plot_primary_razzled_protonScore.root");

    TCanvas *c16 = new TCanvas("c16", "c16", 1080, 1080);
  	_histStack_primary_razzled_pionScore.DrawStack(c16, Utility::kPrimaryRazzledPionScore);
    c16->Print("plots/plot_primary_razzled_pionScore.root");

    TCanvas *c17 = new TCanvas("c17", "c17", 1080, 1080);
  	_histStack_primary_razzled_electronScore.DrawStack(c17, Utility::kPrimaryRazzledElectronScore);
    c17->Print("plots/plot_primary_razzled_electronScore.root");

    TCanvas *c18 = new TCanvas("c18", "c18", 1080, 1080);
  	_histStack_primary_razzled_photonScore.DrawStack(c18, Utility::kPrimaryRazzledPhotonScore);
    c18->Print("plots/plot_primary_razzled_photonScore.root");

    TCanvas *c19 = new TCanvas("c19", "c19", 1080, 1080);
  	_histStack_secondary_razzled_electronScore.DrawStack(c19, Utility::kSecondaryRazzledElectronScore);
    c19->Print("plots/plot_secondary_razzled_electronScore.root");

    TCanvas *c20 = new TCanvas("c20", "c20", 1080, 1080);
  	_histStack_secondary_razzled_photonScore.DrawStack(c20, Utility::kSecondaryRazzledPhotonScore);
    c20->Print("plots/plot_secondary_razzled_photonScore.root");
    
    TCanvas *c20a = new TCanvas("c20a", "c20a", 1080, 1080);
  	_histStack_secondary_shower_energy.DrawStack(c20a, Utility::kSecondaryShowerEnergy);
    c20a->Print("plots/plot_secondary_shower_energy.root");

    TCanvas *c21 = new TCanvas("c21", "c21", 1080, 1080);
  	_histStack_n_pion_tracks.DrawStack(c21, Utility::kNPionTracks);
    c21->Print("plots/plot_n_pion_tracks.root");

    TCanvas *c22 = new TCanvas("c22", "c22", 1080, 1080);
  	_histStack_candidate_opening_angle.DrawStack(c22, Utility::kOpeningAngle);
    c22->Print("plots/plot_candidate_opening_angle.root");

    std::cout << "Exiting Selection Driver Class" << std::endl;
}