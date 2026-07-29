#ifndef BATCHPIPELINE_H
#define BATCHPIPELINE_H
#include "Pipeline.h"

class BatchPipeline : Pipeline {
    protected:
        void extract();
        void load();
};

#endif