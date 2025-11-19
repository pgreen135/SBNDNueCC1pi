#include "../include/Utility.h"

#include <iostream>
#include <cmath>

// Constructor
Utility::Utility() {
	
	std::cout << "Initialising Utilities Class" << std::endl;

}

// Function to check if point is within fiducial volume (FV)
bool Utility::inFV(const double x, const double y, const double z) const {
	// check the point is in the boundary
											
	if ( 	x   >= -190 && x <= 190
		 && y   >= -190 && y <= 190
	  	 && z   >= 10 && z <= 450  ) {
	  	return true;
	}
	
	// test for intrinsic nue samples: AV with 10cm buffer
	/*
	if ( 	x   >= -200 && x <= 200
		 && y   >= -200 && y <= 200
	  	 && z   >= 0 && z <= 500  ) {
	  	return true;
	}
	*/
	else return false;
}

// Function to check if point is within containment volume (CV)
bool Utility::inCV(const double x, const double y, const double z) const {
	// check the point is in the boundary 										
	if ( 	x   >= -195 && x <= 195
		 && y   >= -195 && y <= 195
	  	 && z   >= 5 && z <= 495  ) {
	  	return true;
	}
	else return false;
}

float Utility::getDistance(const float x1, const float y1, const float z1, 
						   const float x2, const float y2, const float z2) const {
	// calculate the distance between two points in 3D space
	return std::sqrt(std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2) + std::pow(z2 - z1, 2));
}