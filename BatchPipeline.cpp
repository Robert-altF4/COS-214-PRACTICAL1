#include "BatchPipeline.h"

BatchPipeline::BatchPipeline(ConnectorFactory* factory) : Pipeline(factory) {}

void BatchPipeline::extract(){
    Connector* created = this->factory->createConnector();
    this->records = created->extract();
    std::cout << "Batch extract: " << this->records.size() << " records\n";
    this->stage = 2;
    delete created;
}

void BatchPipeline::load(){
    std::cout << "Batch load: " << this->records.size() << " records written\n";
    this->stage = 4;

}