#ifndef PIPELINE_H
#define PIPELINE_H

#include <vector>;
#include <string>;
#include <iostream>;
#include <map>;

#include "Transformation.h"
//#include "ConnectorFactory.h"
//#include "RunCheckpoint"

class Pipeline 
{
    protected:
        ConnectorFactory* factory;
        std::vector<Transformation*> steps;
        int stage;
        std::vector<std::string> records;
        void connect();
        void extract();
        void transform(); 
        void load();

    public: 
        Pipeline(ConnectorFactory*);
        void run();
        void addStep(Transformation*);
        RunCheckpoint* createCheckpoint();
        void restore(RunCheckpoint*); 
        virtual ~Pipeline();

}




#endif