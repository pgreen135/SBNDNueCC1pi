#ifndef EVENTCONTAINER_H
#define EVENTCONTAINER_H

// class to read and contain events from flat caf

#include <string>
#include <vector>

#include <TTree.h>

#include "../include/Utility.h"

class EventContainer {

    public:

    // ---------------------------------------

    // Constructor
	EventContainer(TTree *tree, const Utility &utility);

    // Classification
    void EventClassifier(Utility::FileTypeEnums type);
    void SliceClassifier(Utility::FileTypeEnums type);
    void InteractionClassifier(Utility::FileTypeEnums type);

    // Reset Event
    void ResetEvent();

	// Destructor
	~EventContainer(){};	

     // ---------------------------------------

     // --- Utility ---
    Utility _utility;

    // --- Event Classification --- 
    std::vector<Utility::ClassificationEnums> classificationNeutrino;
    std::vector<Utility::ClassificationEnums> classificationSlice;

    std::vector<Utility::InteractionEnums> interactionModeNeutrino;

    // --- Selection Information ---
    bool selectedEvent; 
    int nSelectedSlices;
    std::vector<bool> selectedSlice;     
    
    // Array size
    static const int MAX_SLC_SIZE = 100;
    static const int MAX_NU_SIZE = 100;
    static const int MAX_PRIM_SIZE = 25000;
    static const int MAX_PFP_SIZE = 25000;

    // --- Header information ---
    unsigned int run;
    unsigned int subrun;
    unsigned int event;

    // --- Truth Information ---
    // Number of true neutrinos in this event
    unsigned long long nnu;

    // Full Neutrino information
    int     nu_length;
    int     nu_pdg          [MAX_NU_SIZE];
    bool    nu_iscc         [MAX_NU_SIZE];
    float   nu_position_x   [MAX_NU_SIZE];
    float   nu_position_y   [MAX_NU_SIZE];
    float   nu_position_z   [MAX_NU_SIZE];
    float   nu_E            [MAX_NU_SIZE];
    short   nu_genie_mode   [MAX_NU_SIZE];

    int     nu_prim_length       [MAX_NU_SIZE];                 // primary particles
    int     nu_prim_totarraysize [MAX_NU_SIZE];                 // total array size (slice * number of primaries)
    int     nu_prim_idx          [MAX_NU_SIZE];                 // index of primary particle in the array
    int     nu_prim_pdg          [MAX_PRIM_SIZE];
    float   nu_prim_genE         [MAX_PRIM_SIZE];

    // Slice Matched Neutrino information
    int     slc_truth_pdg             [MAX_SLC_SIZE];
    bool    slc_truth_iscc            [MAX_SLC_SIZE];
    float   slc_truth_position_x      [MAX_SLC_SIZE];
    float   slc_truth_position_y      [MAX_SLC_SIZE];
    float   slc_truth_position_z      [MAX_SLC_SIZE];

    // Slice truth matched primary particles
    int     slc_truth_prim_length        [MAX_SLC_SIZE];
    int     slc_truth_prim_totarraysize  [MAX_SLC_SIZE];       // total array size (slice * number of primaries)
    int     slc_truth_prim_idx           [MAX_SLC_SIZE];       // index of primary particle in the array
    int     slc_truth_prim_pdg           [MAX_PRIM_SIZE];
    float   slc_truth_prim_genE          [MAX_PRIM_SIZE];

    // --- Reconstructed Information ---

    // Number of slices in this event
    int nslc;

    // Slice Information
    int     slc_length;
    bool    slc_is_clear_cosmic     [MAX_SLC_SIZE];
    float   slc_nu_score            [MAX_SLC_SIZE]; 
    float   slc_fmatch_score        [MAX_SLC_SIZE];
    float   slc_fmatch_time         [MAX_SLC_SIZE];
    float   slc_opt0_score          [MAX_SLC_SIZE];
    float   slc_opt0_time           [MAX_SLC_SIZE];

    // Vertex
    float   slc_vertex_x    [MAX_SLC_SIZE];
    float   slc_vertex_y    [MAX_SLC_SIZE];
    float   slc_vertex_z    [MAX_SLC_SIZE];

    // PFP Information     
    int     slc_reco_pfp_length                  [MAX_SLC_SIZE];      
    int     slc_reco_pfp_totarraysize            [MAX_SLC_SIZE];
    int     slc_reco_pfp_idx                     [MAX_SLC_SIZE];

    // Derived PFP information
    std::vector<int> slc_derived_nTracks;
    std::vector<int> slc_derived_nShowers;
    std::vector<int> slc_derived_nShowersAboveThreshold;

    std::vector<int> slc_derived_primaryTrackID;      // ID of primary track
    std::vector<int> slc_derived_primaryShowerID;     // ID of primary shower
    std::vector<int> slc_derived_secondaryShowerID;   // ID of secondary shower

    std::vector<int> slc_derived_nPionLikeTracks;
    std::vector<int> slc_derived_pionCandidateID;
    std::vector<float> slc_derived_candidateOpeningAngle;

    // General PFP variables
    int     slc_reco_pfp_id                      [MAX_PFP_SIZE];          // PFP ID
    float   slc_reco_pfp_trackScore              [MAX_PFP_SIZE];          // Track/Shower score

    // Razzled PFP variables
    float   slc_reco_pfp_razzled_muonScore       [MAX_PFP_SIZE];          // Muon score
    float   slc_reco_pfp_razzled_protonScore     [MAX_PFP_SIZE];          // Proton score
    float   slc_reco_pfp_razzled_pionScore       [MAX_PFP_SIZE];          // Pion score
    float   slc_reco_pfp_razzled_electronScore   [MAX_PFP_SIZE];          // Electron score
    float   slc_reco_pfp_razzled_photonScore     [MAX_PFP_SIZE];          // Photon score

    // Track PFP variables
    float   slc_reco_pfp_trk_start_x             [MAX_PFP_SIZE];          // Track start x position
    float   slc_reco_pfp_trk_start_y             [MAX_PFP_SIZE];          // Track start y position
    float   slc_reco_pfp_trk_start_z             [MAX_PFP_SIZE];          // Track start z position
    
    float   slc_reco_pfp_trk_end_x               [MAX_PFP_SIZE];          // Track end x position
    float   slc_reco_pfp_trk_end_y               [MAX_PFP_SIZE];          // Track end y position
    float   slc_reco_pfp_trk_end_z               [MAX_PFP_SIZE];          // Track end z position

    float   slc_reco_pfp_trk_dir_x               [MAX_PFP_SIZE];          // Track start x direction
    float   slc_reco_pfp_trk_dir_y               [MAX_PFP_SIZE];          // Track start y direction
    float   slc_reco_pfp_trk_dir_z               [MAX_PFP_SIZE];          // Track start z direction

    float   slc_reco_pfp_trk_len                 [MAX_PFP_SIZE];          // Track length

    short int   slc_reco_pfp_trk_bestplane       [MAX_PFP_SIZE];          // Track best wire plane
    
    float   slc_reco_pfp_trk_chi2pid_0_muon      [MAX_PFP_SIZE];          // Track Chi2 muon, plane 0
    float   slc_reco_pfp_trk_chi2pid_1_muon      [MAX_PFP_SIZE];          // Track Chi2 muon, plane 1
    float   slc_reco_pfp_trk_chi2pid_2_muon      [MAX_PFP_SIZE];          // Track Chi2 muon, plane 2
    float   slc_reco_pfp_trk_chi2pid_0_proton    [MAX_PFP_SIZE];          // Track Chi2 proton, plane 0
    float   slc_reco_pfp_trk_chi2pid_1_proton    [MAX_PFP_SIZE];          // Track Chi2 proton, plane 1
    float   slc_reco_pfp_trk_chi2pid_2_proton    [MAX_PFP_SIZE];          // Track Chi2 proton, plane 2
    float   slc_reco_pfp_trk_chi2pid_0_pion      [MAX_PFP_SIZE];          // Track Chi2 pion, plane 0
    float   slc_reco_pfp_trk_chi2pid_1_pion      [MAX_PFP_SIZE];          // Track Chi2 pion, plane 1
    float   slc_reco_pfp_trk_chi2pid_2_pion      [MAX_PFP_SIZE];          // Track Chi2 pion, plane 2

    // Derived Track PFP variables
    float slc_reco_pfp_trk_distance              [MAX_PFP_SIZE];          // Track start distance from vertex

    // Shower PFP variables
    float  slc_reco_pfp_shw_start_x              [MAX_PFP_SIZE];          // Shower start x position
    float  slc_reco_pfp_shw_start_y              [MAX_PFP_SIZE];          // Shower start y position
    float  slc_reco_pfp_shw_start_z              [MAX_PFP_SIZE];          // Shower start z position

    float  slc_reco_pfp_shw_dir_x                [MAX_PFP_SIZE];          // Shower start x direction
    float  slc_reco_pfp_shw_dir_y                [MAX_PFP_SIZE];          // Shower start y direction
    float  slc_reco_pfp_shw_dir_z                [MAX_PFP_SIZE];          // Shower start z direction

    float  slc_reco_pfp_shw_bestplane_energy     [MAX_PFP_SIZE];          // Shower energy, best wire plane
    float  slc_reco_pfp_shw_bestplane_dEdx       [MAX_PFP_SIZE];          // Shower dEdx, best wire plane
    float  slc_reco_pfp_shw_conversion_gap       [MAX_PFP_SIZE];          // Shower conversion gap
    float  slc_reco_pfp_shw_open_angle           [MAX_PFP_SIZE];          // Shower opening angle (Moliere radius?)

};

#endif