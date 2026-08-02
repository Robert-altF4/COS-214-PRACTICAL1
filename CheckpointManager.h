#ifndef CHECKPOINTMANAGER_H
#define CHECKPOINTMANAGER_H

#include <string>
#include <vector>
#include "RunCheckpoint.h"

class CheckpointManager{
    public:
        void save(RunCheckpoint*);
        RunCheckpoint* undo();
        ~CheckpointManager();
    private:
        std::vector<RunCheckpoint*> history;
};

#endif