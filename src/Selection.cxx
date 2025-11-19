#include "../include/Selection.h"

#include <iostream>

#include "TVector3.h"

// Constructor
Selection::Selection(const Utility &util): _utility{ util } {
	
	std::cout << "Initialising Selection Class" << std::endl;

}

// Toy selection
bool Selection::ApplyToySelection(EventContainer &_event, Utility::FileTypeEnums type) {

    // reset event
    _event.ResetEvent();

    // classify event and slices
    _event.EventClassifier(type);
    _event.SliceClassifier(type);
    _event.InteractionClassifier(type);

    // loop over slices
    int selected_slices = 0;
    std::vector<bool> passSelection(_event.slc_length, false);

    for (int slc = 0; slc < _event.slc_length; slc++) {

        // clear cosmic rejection
        if (_event.slc_is_clear_cosmic[slc]) continue;

        // neutrino score
        if (_event.slc_nu_score[slc] < 0.5) continue;

        // flash matching variables look odd, need to re-visit
        // flash in time with beam
        //if (_event.slc_fmatch_time[slc] < 0 || _event.slc_fmatch_time[slc] > 2.2) continue; 
        if (_event.slc_opt0_time[slc] < 0.3 || _event.slc_opt0_time[slc] > 1.9) continue;      

        // flash match score
        //if (_event.slc_fmatch_score[slc] > 15.0) continue;
        if (_event.slc_opt0_score[slc] < 100) continue;
        
        // vertex in fiducial volume
        bool inFV = _utility.inFV(_event.slc_vertex_x[slc], _event.slc_vertex_y[slc], _event.slc_vertex_z[slc]);
        if (!inFV) continue;

        // loop through PFPs in slice
        // count number of tracks and shower and identify primary track (longest) and shower (most energetic)
        int nTracks = 0;
        int nShowers = 0;
        int nShowersAboveThreshold = 0;

        int primaryTrackID = -1; // index of primary track (longest)
        float primaryTrackLength = -1.0;

        int primaryShowerID = -1; // index of primary shower (most energetic)
        float primaryShowerEnergy = -1.0;

        int secondaryShowerID = -1; // index of secondary shower (next most energetic)
        float secondaryShowerEnergy = -1.0;
        
        for (int pfp = _event.slc_reco_pfp_idx[slc]; pfp < _event.slc_reco_pfp_idx[slc] + _event.slc_reco_pfp_length[slc]; pfp++) {

            // check if PFP has valid track / shower score
            if (_event.slc_reco_pfp_trackScore[pfp] < 0.0 || _event.slc_reco_pfp_trackScore[pfp] > 1.0) continue;

            // calculate and populate distance to vertex
            _event.slc_reco_pfp_trk_distance[pfp] = _utility.getDistance(
                _event.slc_reco_pfp_trk_start_x[pfp], 
                _event.slc_reco_pfp_trk_start_y[pfp], 
                _event.slc_reco_pfp_trk_start_z[pfp], 
                _event.slc_vertex_x[slc], 
                _event.slc_vertex_y[slc], 
                _event.slc_vertex_z[slc]
            );
            
            // showers
            if (_event.slc_reco_pfp_trackScore[pfp] <= 0.5) {

                // check start in FV
                if (!_utility.inFV(_event.slc_reco_pfp_shw_start_x[pfp], _event.slc_reco_pfp_shw_start_y[pfp], _event.slc_reco_pfp_shw_start_z[pfp])) continue;

                // check if this is the primary shower
                if (_event.slc_reco_pfp_shw_bestplane_energy[pfp] > primaryShowerEnergy) {
                    // set secondary shower to old primary
                    secondaryShowerEnergy = primaryShowerEnergy;
                    secondaryShowerID = primaryShowerID;

                    // set new primary shower
                    primaryShowerEnergy = _event.slc_reco_pfp_shw_bestplane_energy[pfp];
                    primaryShowerID = pfp;
                }
                else if (_event.slc_reco_pfp_shw_bestplane_energy[pfp] > secondaryShowerEnergy) {
                    // set secondary shower to this one
                    secondaryShowerEnergy = _event.slc_reco_pfp_shw_bestplane_energy[pfp];
                    secondaryShowerID = pfp;
                }                

                // increment counter
                nShowers++;
                if (_event.slc_reco_pfp_shw_bestplane_energy[pfp] > 0.1) nShowersAboveThreshold++; // 100 MeV threshold
            }
            // tracks
            else if (_event.slc_reco_pfp_trackScore[pfp] > 0.5) {

                // check start in FV
                if (!_utility.inFV(_event.slc_reco_pfp_trk_start_x[pfp], _event.slc_reco_pfp_trk_start_y[pfp], _event.slc_reco_pfp_trk_start_z[pfp])) continue;

                // check if this is the primary track
                if (_event.slc_reco_pfp_trk_len[pfp] > primaryTrackLength) {
                    primaryTrackLength = _event.slc_reco_pfp_trk_len[pfp];
                    primaryTrackID = pfp;
                }
                
                // increment counter
                nTracks++;
            }
        }

        _event.slc_derived_nTracks[slc] = nTracks;
        _event.slc_derived_primaryTrackID[slc] = primaryTrackID; 

        _event.slc_derived_nShowers[slc] = nShowers;
        _event.slc_derived_nShowersAboveThreshold[slc] = nShowersAboveThreshold;   
        _event.slc_derived_primaryShowerID[slc] = primaryShowerID;
        _event.slc_derived_secondaryShowerID[slc] = secondaryShowerID;
        
        // check if we have at least one track and one shower
        if (_event.slc_derived_nTracks[slc]  == 0 || _event.slc_derived_nShowers[slc] == 0) continue;        

        // --- electron shower selection and neutral pion rejection ---
        // shower energy above threshold
        if (_event.slc_reco_pfp_shw_bestplane_energy[primaryShowerID] < 0.2) continue; // 200 MeV

        // primary shower electron-like
        if (_event.slc_reco_pfp_razzled_electronScore[primaryShowerID] < 0.925) continue;

        // check for energetic second shower, above 100 MeV
        if (secondaryShowerID != -1){
            if (_event.slc_reco_pfp_shw_bestplane_energy[secondaryShowerID] > 0.1) continue;
        }        

        // --- muon rejection ---
        
        // check primary track isn't muon-like
        // track containment
        if (!_utility.inCV(_event.slc_reco_pfp_trk_end_x[primaryTrackID], 
                            _event.slc_reco_pfp_trk_end_y[primaryTrackID], 
                            _event.slc_reco_pfp_trk_end_z[primaryTrackID])) continue;

        // track separation from vertex (rejects events with a spurious leading track)
        if (_event.slc_reco_pfp_trk_distance[primaryTrackID] > 10) continue; 

        // track length
        if (_event.slc_reco_pfp_trk_len[primaryTrackID] > 150) continue; // 150 cm

        // check not muon-like
        if (_event.slc_reco_pfp_razzled_muonScore[primaryTrackID] > 0.5) continue;

        // -- pion identification and proton rejection --        

        int nPionLikeTracks = 0; // count pion-like tracks
        int pionCandidateID = -1; // index of pion-like track

        // loop through track pfps 
        for (int pfp = _event.slc_reco_pfp_idx[slc]; pfp < _event.slc_reco_pfp_idx[slc] + _event.slc_reco_pfp_length[slc]; pfp++) {

            // check if PFP has valid track score
            if (_event.slc_reco_pfp_trackScore[pfp] < 0.0 || _event.slc_reco_pfp_trackScore[pfp] > 1.0) continue;

            // check if this is a track PFP
            if (_event.slc_reco_pfp_trackScore[pfp] <= 0.5) continue;

            // track separation from vertex
            if (_event.slc_reco_pfp_trk_distance[pfp] > 3) continue; // 4 cm

            // track contained
            if (!_utility.inCV(_event.slc_reco_pfp_trk_end_x[pfp], 
                                _event.slc_reco_pfp_trk_end_y[pfp], 
                                _event.slc_reco_pfp_trk_end_z[pfp])) continue;
        
            // track length
            if (_event.slc_reco_pfp_trk_len[primaryTrackID] < 20) continue; // 20 cm
            if (_event.slc_reco_pfp_trk_len[primaryTrackID] > 150) continue; // 150 cm

            // track proton-like score
            //if (_event.slc_reco_pfp_razzled_protonScore[pfp] > 0.2) continue;

            nPionLikeTracks++;
            pionCandidateID = pfp;
        }

        _event.slc_derived_nPionLikeTracks[slc] = nPionLikeTracks;
        _event.slc_derived_pionCandidateID[slc] = pionCandidateID;

        //if (nPionLikeTracks != 1) continue; // require one pion-like track

        // calculate electon-pion opening angle
        // electron direction
        TVector3 reco_elec_dir(_event.slc_reco_pfp_shw_dir_x[primaryShowerID], _event.slc_reco_pfp_shw_dir_y[primaryShowerID], _event.slc_reco_pfp_shw_dir_z[primaryShowerID]); 
        reco_elec_dir.Unit();       

        // pion direction
        TVector3 reco_pion_dir(_event.slc_reco_pfp_trk_dir_x[pionCandidateID], _event.slc_reco_pfp_trk_dir_y[pionCandidateID], _event.slc_reco_pfp_trk_dir_z[pionCandidateID]); 
        reco_pion_dir.Unit();
        
        // opening angle
        _event.slc_derived_candidateOpeningAngle[slc] = reco_pion_dir.Angle(reco_elec_dir) * 180 / 3.14159; 

        passSelection[slc] = true;
        selected_slices++;
        
    }
        
    
    if ( selected_slices > 0) {
        _event.selectedEvent = true;
        _event.nSelectedSlices = selected_slices;
        _event.selectedSlice = passSelection;
        return true;
    }
    else {
        return false;
    }
}
