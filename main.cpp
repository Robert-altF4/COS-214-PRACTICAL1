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
    CheckpointManager manage;
    pipeline->run();
    RunCheckpoint* checkpoint = pipeline->createCheckpoint();
    manage.save(checkpoint);
    RunCheckpoint* restore = manage.undo();
    if (restore != nullptr) {
        std::cout << " undo stage" << restore->getStage() << "\n";
        std::cout << " record count " << restore->getRecords().size() << "\n";
        pipeline->restore(restore);
    }
    delete pipeline;
    delete checkpoint; 
    return 0;
}