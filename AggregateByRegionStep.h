#ifndef AGGREGATEBYREGIONSTEP_H
#define AGGREGATEBYREGIONSTEP_H

#include "Transformation.h";

class AggregationByRegionStep : Transformation {
    public: 
        Transformation* clone();
        std::vector<std::string> apply(std::string s);
};


#endif