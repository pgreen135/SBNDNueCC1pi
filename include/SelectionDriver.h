#ifndef SELECTIONDRIVER_H
#define SELECTIONDRIVER_H

// driver class to run selections over datasets and create plots

#include <string>

#include "../include/Utility.h"

class SelectionDriver {

public:	

	// ----------------------------------
	// Constructor
	SelectionDriver();

	// Destructor
	~SelectionDriver(){};

	// Run Toy Selection, for testing
    void runToySelection();

protected:

	// classes
	Utility _utility;

	// base directories

    // file names
	std::string filename_data = "/exp/sbnd/data/users/pgreen/MCP2025BSamples/data_MCP2025B_02_DevSample_bnblight_v10_06_00_02_flatcaf_sbnd.root"; 
	std::string filename_intime_cosmics = "/exp/sbnd/data/users/pgreen/MCP2025BSamples/mc_MCP2025B_5e18_02_prodcorsika_proton_intime_sbnd_CV_caf_flat_caf_sbnd_part*.root";
	std::string filename_standard_overlay = "/exp/sbnd/data/users/pgreen/MCP2025BSamples/mc_MCP2025B_5e18_02_prodgenie_corsika_proton_rockbox_sbnd_CV_caf_flat_caf_sbnd_part*.root";
	std::string filename_ccnue_overlay = "/exp/sbnd/data/users/pgreen/CCNueSamples/ccnue_v10_06_02_aurora_part1.root";

	// normalisation factors
	double normalisation_weight_data = 1; // 4.60e18
	double normalisation_weight_standard_overlay = 3e20 / 1.474103e+19; // 1.474103e+19 POT
	double normalisation_weight_ccnue_overlay = 3e20 / 3.61152e+21; // 3.61152e+21 POT --> NUES
	double normalisation_weight_intime_cosmics = ((1 - 0.08) * 9.55e+05) * (3e20/4.6e18) / 149369500; // 149369500 triggers, f = 0.08

};

#endif