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
    // TransformationRegistry registry;
    // registry.registerStep("dedup", new DeduplicateStep());
    // registry.registerStep("aggregate", new AggregationByRegionStep()); 
    // Pipeline* pipeline = new BatchPipeline(new PostgresFactory());
    // pipeline->addStep(registry.create("dedup"));
    // pipeline->addStep(registry.create("aggregate"));
    // CheckpointManager cpManager;
    // pipeline->run();
    // RunCheckpoint* checkpoint = pipeline->createCheckpoint();
    // cpManager.save(checkpoint);
    // delete pipeline;
    // delete checkpoint;
    // std::cout << "Pipeline test complete and memory cleaned up." << std::endl;
    // return 0;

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
    Transformation* missing = registry.create("does_not_exist");
    if (missing == nullptr) {
        std::cout << " -> Successfully handled missing prototype (returned nullptr).\n";
    }
    registry.registerStep("dedup", new DeduplicateStep()); 
    RunCheckpoint* restoredCheckpoint = cpManager.undo();
    if (restoredCheckpoint != nullptr) {
        std::cout << " -> Undo successful. Checkpoint Stage: " << restoredCheckpoint->getStage() << "\n";
        std::cout << " -> Checkpoint Records Count: " << restoredCheckpoint->getRecords().size() << "\n";
        std::cout << " -> Restoring state to pipeline...\n";
        pipeline->restore(restoredCheckpoint);
        std::cout << " -> Restore completed without errors.\n";
    }
    std::cout << "\n[Test 4] StreamingPipeline with RestApiFactory:\n";
    Pipeline* streamPipeline = new StreamingPipeline(new RestApiFactory());
    streamPipeline->run();
    Transformation* tempDedup = registry.create("dedup");
    std::vector<std::string> emptyList;
    std::vector<std::string> singleList = {"only_one"};
    std::vector<std::string> emptyRes = tempDedup->apply(emptyList);
    std::vector<std::string> singleRes = tempDedup->apply(singleList);
    std::cout << " -> Empty list dedup returned size: " << emptyRes.size() << "\n";
    std::cout << " -> Single list dedup returned size: " << singleRes.size() << "\n";
    delete pipeline;
    delete checkpoint; 
    delete streamPipeline;
    delete tempDedup;
    return 0;
}