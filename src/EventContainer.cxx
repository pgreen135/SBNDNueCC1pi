#include "../include/EventContainer.h"

#include <iostream>

// Constructor
EventContainer::EventContainer(TTree *tree, const Utility &utility): _utility{ utility } {

    std::cout << "Initialising Event Container Class" << std::endl;

	// set tree addresses
	// event properties
    tree->SetBranchAddress("rec.hdr.run", &run);
	tree->SetBranchAddress("rec.hdr.subrun", &subrun);
	tree->SetBranchAddress("rec.hdr.evt", &event);

    // truth information
    tree->SetBranchAddress("rec.mc.nnu", &nnu);

    // neutrino information
    tree->SetBranchAddress("rec.mc.nu..length",           &nu_length);
    tree->SetBranchAddress("rec.mc.nu.pdg",               &nu_pdg);
    tree->SetBranchAddress("rec.mc.nu.iscc",              &nu_iscc);
    tree->SetBranchAddress("rec.mc.nu.position.x",        &nu_position_x);
    tree->SetBranchAddress("rec.mc.nu.position.y",        &nu_position_y);
    tree->SetBranchAddress("rec.mc.nu.position.z",        &nu_position_z);
    tree->SetBranchAddress("rec.mc.nu.E",                 &nu_E);
    tree->SetBranchAddress("rec.mc.nu.genie_mode",        &nu_genie_mode);

    tree->SetBranchAddress("rec.mc.nu.prim..length",        &nu_prim_length);
    tree->SetBranchAddress("rec.mc.nu.prim..totarraysize",  &nu_prim_totarraysize);
    tree->SetBranchAddress("rec.mc.nu.prim..idx",           &nu_prim_idx);
    tree->SetBranchAddress("rec.mc.nu.prim.pdg",            &nu_prim_pdg);
    tree->SetBranchAddress("rec.mc.nu.prim.genE",           &nu_prim_genE);

    // slice truth matched neutrino information
    tree->SetBranchAddress("rec.slc.truth.pdg",         &slc_truth_pdg);
    tree->SetBranchAddress("rec.slc.truth.iscc",        &slc_truth_iscc);
    tree->SetBranchAddress("rec.slc.truth.position.x",  &slc_truth_position_x);
    tree->SetBranchAddress("rec.slc.truth.position.y",  &slc_truth_position_y);
    tree->SetBranchAddress("rec.slc.truth.position.z",  &slc_truth_position_z);  

    tree->SetBranchAddress("rec.slc.truth.prim..length",        &slc_truth_prim_length);
    tree->SetBranchAddress("rec.slc.truth.prim..totarraysize",  &slc_truth_prim_totarraysize);
    tree->SetBranchAddress("rec.slc.truth.prim..idx",           &slc_truth_prim_idx);
    tree->SetBranchAddress("rec.slc.truth.prim.pdg",            &slc_truth_prim_pdg);
    tree->SetBranchAddress("rec.slc.truth.prim.genE",           &slc_truth_prim_genE);  

    // reconstructed information
    tree->SetBranchAddress("rec.nslc",  &nslc);

    // slice information
    tree->SetBranchAddress("rec.slc..length",           &slc_length);
    tree->SetBranchAddress("rec.slc.is_clear_cosmic",   &slc_is_clear_cosmic);
    tree->SetBranchAddress("rec.slc.nu_score",          &slc_nu_score);
    tree->SetBranchAddress("rec.slc.fmatch.score",      &slc_fmatch_score);
    tree->SetBranchAddress("rec.slc.fmatch.time",       &slc_fmatch_time);
    tree->SetBranchAddress("rec.slc.opt0.score",        &slc_opt0_score);
    tree->SetBranchAddress("rec.slc.opt0.time",         &slc_opt0_time);

    // vertex information
    tree->SetBranchAddress("rec.slc.vertex.x",          &slc_vertex_x);
    tree->SetBranchAddress("rec.slc.vertex.y",          &slc_vertex_y);
    tree->SetBranchAddress("rec.slc.vertex.z",          &slc_vertex_z);

    // PFP Information     
    tree->SetBranchAddress("rec.slc.reco.pfp..length",           &slc_reco_pfp_length);
    tree->SetBranchAddress("rec.slc.reco.pfp..totarraysize",    &slc_reco_pfp_totarraysize);
    tree->SetBranchAddress("rec.slc.reco.pfp..idx",              &slc_reco_pfp_idx);

    // General PFP variables
    tree->SetBranchAddress("rec.slc.reco.pfp.id",               &slc_reco_pfp_id);
    tree->SetBranchAddress("rec.slc.reco.pfp.trackScore",       &slc_reco_pfp_trackScore);

    // CRUMBS
    // does this still exist?

    // Razzled PID
    tree->SetBranchAddress("rec.slc.reco.pfp.razzled.muonScore",    &slc_reco_pfp_razzled_muonScore);
    tree->SetBranchAddress("rec.slc.reco.pfp.razzled.protonScore",  &slc_reco_pfp_razzled_protonScore);
    tree->SetBranchAddress("rec.slc.reco.pfp.razzled.pionScore",    &slc_reco_pfp_razzled_pionScore);
    tree->SetBranchAddress("rec.slc.reco.pfp.razzled.electronScore", &slc_reco_pfp_razzled_electronScore);
    tree->SetBranchAddress("rec.slc.reco.pfp.razzled.photonScore",   &slc_reco_pfp_razzled_photonScore);

    // Track PFP variables
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.start.x",     &slc_reco_pfp_trk_start_x);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.start.y",     &slc_reco_pfp_trk_start_y);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.start.z",     &slc_reco_pfp_trk_start_z);
    
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.end.x",       &slc_reco_pfp_trk_end_x);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.end.y",       &slc_reco_pfp_trk_end_y);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.end.z",       &slc_reco_pfp_trk_end_z);

    tree->SetBranchAddress("rec.slc.reco.pfp.trk.dir.x",       &slc_reco_pfp_trk_dir_x);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.dir.y",       &slc_reco_pfp_trk_dir_y);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.dir.z",       &slc_reco_pfp_trk_dir_z);
    
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.len",         &slc_reco_pfp_trk_len);

    tree->SetBranchAddress("rec.slc.reco.pfp.trk.bestplane",                &slc_reco_pfp_trk_bestplane);

    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.0.chi2_muon",      &slc_reco_pfp_trk_chi2pid_0_muon);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.1.chi2_muon",      &slc_reco_pfp_trk_chi2pid_1_muon);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.2.chi2_muon",      &slc_reco_pfp_trk_chi2pid_2_muon);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.0.chi2_proton",    &slc_reco_pfp_trk_chi2pid_0_proton);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.1.chi2_proton",    &slc_reco_pfp_trk_chi2pid_1_proton);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.2.chi2_proton",    &slc_reco_pfp_trk_chi2pid_2_proton);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.0.chi2_pion",      &slc_reco_pfp_trk_chi2pid_0_pion);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.1.chi2_pion",      &slc_reco_pfp_trk_chi2pid_1_pion);
    tree->SetBranchAddress("rec.slc.reco.pfp.trk.chi2pid.2.chi2_pion",      &slc_reco_pfp_trk_chi2pid_2_pion);

    // Shower PFP variables
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.start.x",    &slc_reco_pfp_shw_start_x);
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.start.y",    &slc_reco_pfp_shw_start_y);
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.start.z",    &slc_reco_pfp_shw_start_z);

    tree->SetBranchAddress("rec.slc.reco.pfp.shw.dir.x",      &slc_reco_pfp_shw_dir_x);
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.dir.y",      &slc_reco_pfp_shw_dir_y);
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.dir.z",      &slc_reco_pfp_shw_dir_z);
    
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.bestplane_energy", &slc_reco_pfp_shw_bestplane_energy);
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.bestplane_dEdx", &slc_reco_pfp_shw_bestplane_dEdx);
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.conversion_gap", &slc_reco_pfp_shw_conversion_gap);
    tree->SetBranchAddress("rec.slc.reco.pfp.shw.open_angle", &slc_reco_pfp_shw_open_angle);

}

 // Classification
 void EventContainer::EventClassifier(Utility::FileTypeEnums type) {
    //std::cout << "Classifying Event" << std::endl;
    
    // --- MC classification --
	if (type == Utility::kMC || type == Utility::kCCNue) {
    
        // loop over true neutrinos
        for (int idx = 0; idx < nu_length; idx++) {

            // check whether neutrino truth PDG is present, otherwise print unclassified warning
            if (nu_pdg[idx] == -1) {
                classificationNeutrino[idx] = Utility::kUnclassified;
                std::cout << "Warning: unclassified neutrino" << std::endl;
                continue;
            }

            // check whether vertex is in the fiducial volume
            bool inFV = _utility.inFV(nu_position_x[idx], nu_position_y[idx], nu_position_z[idx]);

            if (!inFV) {
                classificationNeutrino[idx] = Utility::kOutFV;
                continue;
            }

            // neutrino identified at this point, count primaries above threshold
            int nElectrons = 0;
            int nProtons = 0;
            int nPiPlus = 0;
            int nPiZero = 0;
            for (int prim = nu_prim_idx[idx]; prim < nu_prim_idx[idx] + nu_prim_length[idx]; prim++) {
                if (nu_prim_pdg[prim] == 11 && (nu_prim_genE[prim] - _utility.kElectronMass) > 0.2) nElectrons++;           // 200 MeV KE threshold
                if (nu_prim_pdg[prim] == 2212 && (nu_prim_genE[prim] - _utility.kProtonMass) > 0.04) nProtons++;            // 40 MeV KE threshold 
                if (std::abs(nu_prim_pdg[prim]) == 211 && (nu_prim_genE[prim] - _utility.kPionPlusMass) > 0.1) nPiPlus++;   // 100 MeV KE threshold 
                if (nu_prim_pdg[prim] == 111) nPiZero++;
            }

            // charged current
            if (nu_iscc[idx]) {
                
                // numu/numubar
                if (std::abs(nu_pdg[idx]) == 14) {
                    if (nPiZero > 0) classificationNeutrino[idx] = Utility::kCCNumupi0;
                    else classificationNeutrino[idx] = Utility::kCCNumuOther;

                    
                    //std::cout << "Numu FOUND: " << "PDG, " << nu_pdg[idx] << ", XYZ: " << nu_position_x[idx] << ", " << nu_position_y[idx] << ", " << nu_position_z[idx];
                    //std::cout << " in Event: " << run << ", " << subrun << ", " << event << std::endl;

                    continue;
                }
                // nue/nuebar 
                else if (std::abs(nu_pdg[idx]) == 12) {
                    // special case for signal nue 1pi+Xp, nue only
                    if (nu_pdg[idx] == 12 && nElectrons == 1 && nPiPlus == 1 && nPiZero == 0) classificationNeutrino[idx] = Utility::kCCNue1piXp;
                    else classificationNeutrino[idx] = Utility::kCCNueOther;
                    continue;
                }
            }
            // neutral current
            else {
                if (nPiZero > 0) classificationNeutrino[idx] = Utility::kNCpi0;
                else classificationNeutrino[idx] = Utility::kNCOther;
                continue;
            }

            // if we reach here, we have an unclassified slice
            classificationNeutrino[idx] = Utility::kUnclassified;
            std::cout << "Warning: unclassified neutrino" << std::endl;

        } // end loop over true neutrinos
    }
    else if (type == Utility::kData) {
        // for data, no neutrino classification
    }
    else {
        std::cout << "Error: Unknown file type for classification" << std::endl;
    }
 }

 void EventContainer::SliceClassifier(Utility::FileTypeEnums type) {
    //std::cout << "Classifying Slices" << std::endl;

    // --- MC classification --
	if (type == Utility::kMC || type == Utility::kCCNue) {
    
        // loop over slices
        for (int slc = 0; slc < slc_length; slc++) {

            // check whether slice neutrino truth information is present, otherwise classify as cosmic
            if (slc_truth_pdg[slc] == -1) {
                classificationSlice[slc] = Utility::kCosmic;
                continue;
            }

            // check whether vertex is in the fiducial volume
            bool inFV = _utility.inFV(slc_truth_position_x[slc], slc_truth_position_y[slc], slc_truth_position_z[slc]);

            if (!inFV) {
                classificationSlice[slc] = Utility::kOutFV;
                continue;
            }

            // neutrino identified at this point, count primaries above threshold
            int nElectrons = 0;
            int nProtons = 0;
            int nPiPlus = 0;
            int nPiZero = 0;
            for (int prim = slc_truth_prim_idx[slc]; prim < slc_truth_prim_idx[slc] + slc_truth_prim_length[slc]; prim++) {
                if (nu_prim_pdg[prim] == 11 && (nu_prim_genE[prim] - _utility.kElectronMass) > 0.2) nElectrons++;           // 200 MeV KE threshold
                if (slc_truth_prim_pdg[prim] == 2212 && (slc_truth_prim_genE[prim] - _utility.kProtonMass) > 0.04) nProtons++;            // 40 MeV KE threshold 
                if (std::abs(slc_truth_prim_pdg[prim]) == 211 && (slc_truth_prim_genE[prim] - _utility.kPionPlusMass) > 0.1) nPiPlus++;  // 100 MeV KE threshold 
                if (slc_truth_prim_pdg[prim] == 111) nPiZero++;
            }
            
            // charged current
            if (slc_truth_iscc[slc]) {
                
                // numu/numubar
                if (std::abs(slc_truth_pdg[slc]) == 14) {
                    if (nPiZero > 0) classificationSlice[slc] = Utility::kCCNumupi0;
                    else classificationSlice[slc] = Utility::kCCNumuOther;
                    continue;
                }
                // nue/nuebar 
                else if (std::abs(slc_truth_pdg[slc]) == 12) {
                    // special case for signal nue 1pi+Xp, nue only
                    if (slc_truth_pdg[slc] == 12 && nPiPlus == 1 && nPiZero == 0) classificationSlice[slc] = Utility::kCCNue1piXp;
                    else if (nPiZero > 0) classificationSlice[slc] = Utility::kCCNuepi0;
                    else if (nPiPlus > 1) classificationSlice[slc] = Utility::kCCNueNpi;
                    else if (nProtons > 0 && nPiPlus == 0 && nPiZero == 0) classificationSlice[slc] = Utility::kCCNueNp0pi;  
                    else classificationSlice[slc] = Utility::kCCNueOther;
                    continue;
                }
            }
            // neutral current
            else {
                if (nPiZero > 0) classificationSlice[slc] = Utility::kNCpi0;
                else classificationSlice[slc] = Utility::kNCOther;
                continue;
            }

            // if we reach here, we have an unclassified slice
            classificationSlice[slc] = Utility::kUnclassified;
            std::cout << "Warning: unclassified slice" << std::endl;

        } // end loop over slices
    }
    else if (type == Utility::kData) {
        // for data, classify all slices as data
        for (int slc = 0; slc < slc_length; slc++) {
            classificationSlice[slc] = Utility::kBeamOn;
        }
    }
    else {
        std::cout << "Error: Unknown file type for classification" << std::endl;
    }
 }

 void EventContainer::InteractionClassifier(Utility::FileTypeEnums type) {
    
    // --- MC classification --
    if (type == Utility::kMC || Utility::kCCNue) { 
        // loop over true neutrinos
        for (int idx = 0; idx < nu_length; idx++) {
            if (nu_genie_mode[idx] == 0) {
                interactionModeNeutrino[idx] = Utility::kQE;
            }
            else if (nu_genie_mode[idx] == 1) {
                interactionModeNeutrino[idx] = Utility::kRES;
            }
            else if (nu_genie_mode[idx] == 2) {
                interactionModeNeutrino[idx] = Utility::kDIS;
            }
            else if (nu_genie_mode[idx] == 3) {
                interactionModeNeutrino[idx] = Utility::kCOH;
            }
            else if (nu_genie_mode[idx] == 10) {
                interactionModeNeutrino[idx] = Utility::kMEC;
            }
            else {
                interactionModeNeutrino[idx] = Utility::kOther;
            }
        }
	}
 }

 // Reset Event
 void EventContainer::ResetEvent() {

    // Reset classification variables
    classificationNeutrino = std::vector<Utility::ClassificationEnums>(nu_length, Utility::kUnclassified);
    classificationSlice = std::vector<Utility::ClassificationEnums>(slc_length, Utility::kUnclassified);
    interactionModeNeutrino = std::vector<Utility::InteractionEnums>(nu_length, Utility::kOther);

    // Reset selection variables
    selectedEvent = false;
    nSelectedSlices = 0;
    selectedSlice = std::vector<bool>(slc_length, false);

    slc_derived_nTracks = std::vector<int>(slc_length, 0);
    slc_derived_nShowers = std::vector<int>(slc_length, 0);
    slc_derived_nShowersAboveThreshold = std::vector<int>(slc_length, 0);

    slc_derived_primaryTrackID = std::vector<int>(slc_length, -1);      // ID of primary track
    slc_derived_primaryShowerID = std::vector<int>(slc_length, -1);     // ID of primary shower
    slc_derived_secondaryShowerID = std::vector<int>(slc_length, -1);   // ID of secondary shower

    slc_derived_nPionLikeTracks = std::vector<int>(slc_length, 0);
    slc_derived_pionCandidateID = std::vector<int>(slc_length, -1); // ID of primary pion-like track
    slc_derived_candidateOpeningAngle = std::vector<float>(slc_length, -9999); // Opening angle of candidate track

    // reset derived arrays to default values
    std::fill_n(slc_reco_pfp_trk_distance, MAX_PFP_SIZE, -1);
 }