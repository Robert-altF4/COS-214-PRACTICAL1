#include "CheckpointManager.h"

// class CheckpointManager{
//     public:

//         ~CheckpointManager();
// };

void CheckpointManager::save(RunCheckpoint* checkpoint)
{
    this->history.push_back(checkpoint);
}

RunCheckpoint* CheckpointManager::undo()
{
    if (history.empty()) return nullptr;
    return history.back();
}

CheckpointManager::~CheckpointManager()
{
    //since Caretaker doesnt control the lifetimes.
}