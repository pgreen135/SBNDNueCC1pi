#ifndef SELECTION_H
#define SELECTION_H

// class containing selection cuts and tools to run selection on an event

#include "../include/Utility.h"
#include "../include/EventContainer.h"

class Selection {

    public:	
        // ----------------------------------
        // Constructor
        Selection(const Utility &util);
    
        // Destructor
        ~Selection(){};

        // Run toy selection
	    bool ApplyToySelection(EventContainer &_evt, Utility::FileTypeEnums type);

    protected:

        const Utility _utility;
};

#endif