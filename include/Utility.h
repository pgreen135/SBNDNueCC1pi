#ifndef UTILITY_H
#define UTILITY_H

// class containing utility functions and enum definitions
// allows suite of utilities to be included where required

class Utility {

public:	
	
	// ----------------------------------
	// Constructor
	Utility();

	// Function to check if point is within FV
	bool inFV(const double x, const double y, const double z) const;

	// Function to check if point is within CV
	bool inCV(const double x, const double y, const double z) const;

	// Function to calculate distance between two points in 3D space
	float getDistance(const float x1, const float y1, const float z1,
					  const float x2, const float y2, const float z2) const;

	// Destructor
	~Utility(){};

    // File types
	enum FileTypeEnums{
		kMC,
		kCCNue, 
		kData
	};

	// Event classification enums
	enum ClassificationEnums {
		kCCNue1piXp,
		kCCNueNpi,
		kCCNuepi0,
		kCCNueNp0pi,
		kCCNueOther,
		kCCNumupi0,
		kCCNumuOther,
		kNCpi0,
		kNCOther,
		kOutFV,
		kCosmic,
		kBeamOn,
		kUnclassified
	};

	// Interaction type enums
	enum InteractionEnums {
		kQE,
		kCOH,
		kRES,
		kDIS,
		kMEC,
		kOther
	};

	// Plot variable enums
	enum PlotVariableEnums {
		kSingleBin,
		kNuScore,
		kFMatchTime,
		kFMatchScore,
		kOpt0Time,
		kOpt0Score,
		kNTracks,
		kNShowers,
		kPrimaryTrackLength,
		kPrimaryTrackDistance,
		kPrimaryTrackBestPlane,
		kPrimaryTrackChi2Pid2Muon,
		kPrimaryTrackChi2Pid2Proton,
		kPrimaryTrackChi2Pid2Pion,
		kPrimaryShowerEnergy,
		kPrimaryShowerdEdx,
		kPrimaryShowerConversionGap,
		kPrimaryShowerOpenAngle,
		kPrimaryRazzledMuonScore,
		kPrimaryRazzledProtonScore,
		kPrimaryRazzledPionScore,
		kPrimaryRazzledElectronScore,
		kPrimaryRazzledPhotonScore,
		kSecondaryRazzledElectronScore,
		kSecondaryRazzledPhotonScore,
		kSecondaryShowerEnergy,
		kNPionTracks,
		kOpeningAngle
	};

	// Particle masses
	static constexpr float kProtonMass = 0.938272; 	// GeV/c^2
	static constexpr float kNeutronMass = 0.939565; 
	static constexpr float kElectronMass = 0.000511; 
	static constexpr float kMuonMass = 0.105658; 
	static constexpr float kPionPlusMass = 0.139570;
	static constexpr float kPionZeroMass = 0.134976; 
};

#endif