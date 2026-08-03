#include <iostream>
#include "TransformationRegistry.h"
#include "Transformation.h"
#include "BatchPipeline.h"
#include "PostgresFactory.h"
#include "CheckpointManager.h"
#include "RunCheckpoint.h"

int main() {
    // 1. Create a TransformationRegistry and register steps
    TransformationRegistry* registry = new TransformationRegistry();
    registry->registerStep("dedup", new DeduplicateStep());
    
    // Note: The assignment specifies AggregateByRegionStep, but utilizing your 
    // exact class name from Transformation.h to ensure it compiles.
    registry->registerStep("aggregate", new AggregationByRegionStep());

    // 2. Create a BatchPipeline with a PostgresFactory
    BatchPipeline* pipeline = new BatchPipeline(new PostgresFactory());

    // 3. Add cloned steps from the registry
    pipeline->addStep(registry->create("dedup"));
    pipeline->addStep(registry->create("aggregate"));

    // 4. Create a CheckpointManager
    CheckpointManager* manager = new CheckpointManager();

    // 5. Call run(), then createCheckpoint() and save() the result
    pipeline->run();
    manager->save(pipeline->createCheckpoint());

    // 6. Delete everything you own so the program is leak-free
    delete manager;
    delete pipeline;
    delete registry;

    return 0;
}