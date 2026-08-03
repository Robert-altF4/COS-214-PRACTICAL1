#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include <vector>
#include <string>
#include <iostream>
#include <map>


class Transformation {
    protected: 
        std::string name;
    public: 
        Transformation(std::string);
        virtual Transformation* clone() =0;
        virtual std::vector<std::string> apply(std::vector<std::string>) = 0;
        std::string getName();
        virtual ~Transformation();
};

class AggregationByRegionStep : public  Transformation {
    public: 
        AggregationByRegionStep();    
        Transformation* clone() override;
        std::vector<std::string> apply(std::vector<std::string>) override;
};

class DeduplicateStep : public  Transformation {
    public: 
        DeduplicateStep();
        Transformation* clone() override;
        std::vector<std::string> apply(std::vector<std::string>) override;
};


#endif