#ifndef TRANSFORMATIONREGISTRY_H
#define TRANSFORMATIONREGISTRY_H

#include <vector>;
#include <string>;
#include <iostream>;
#include <map>;
#include "Transformation.h";


class TransformationRegistry : Transformation {
    public: 
        void registerStep(std::string, Transformation*);
        Transformation* create(std::string);
        virtual ~TransformationRegistry();

    private:
        std::map<std::string, Transformation*> prototypes();
};


#endif