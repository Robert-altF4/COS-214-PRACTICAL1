#ifndef DEDUPLICATESTEP_H
#define DEDUPLICATESTEP_H

#include "Transformation.h";

class DeduplicateStep : Transformation {
    public: 
        Transformation* clone();
        std::vector<std::string> apply(std::string s);
};


#endif