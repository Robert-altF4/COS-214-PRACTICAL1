#include <iostream>
#include "TransformationRegistry.h"
#include "Transformation.h"
#include "BatchPipeline.h"
#include "PostgresFactory.h"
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
    delete pipeline;
    delete checkpoint;
    std::cout << "Pipeline test complete and memory cleaned up." << std::endl;
    return 0;
}