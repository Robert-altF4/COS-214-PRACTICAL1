#include <iostream>
#include <vector>
#include "TransformationRegistry.h"
#include "Transformation.h"
#include "BatchPipeline.h"
#include "StreamingPipeline.h"   
#include "PostgresFactory.h"
#include "RestApiFactory.h"       
#include "CheckpointManager.h"
#include "RunCheckpoint.h"

int main() {
    TransformationRegistry registry;
    registry.registerStep("dedup", new DeduplicateStep());
    registry.registerStep("aggregate", new AggregationByRegionStep()); 
    Pipeline* pipeline = new BatchPipeline(new PostgresFactory());
    pipeline->addStep(registry.create("dedup"));
    pipeline->addStep(registry.create("aggregate"));
    CheckpointManager cpManager;
    pipeline->run();
    RunCheckpoint* checkpoint = pipeline->createCheckpoint();
    cpManager.save(checkpoint);
    RunCheckpoint* restoredCheckpoint = cpManager.undo();
    if (restoredCheckpoint != nullptr) {
        std::cout << " undo stage" << restoredCheckpoint->getStage() << "\n";
        std::cout << " record count " << restoredCheckpoint->getRecords().size() << "\n";
        pipeline->restore(restoredCheckpoint);
    }
    delete pipeline;
    delete checkpoint; 
    return 0;
}