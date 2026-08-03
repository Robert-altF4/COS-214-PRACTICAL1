#include "StreamingPipeline.h"

StreamingPipeline::StreamingPipeline(ConnectorFactory* x): Pipeline(x){
    
}

void StreamingPipeline::extract(){
    Connector* created = this->factory->createConnector();
    this->records = created->extract();
    std::cout << "Streaming extract: " << this->records.size() << " records\n";
    this->stage = 2;
    delete created;
}

void StreamingPipeline::load(){
    std::cout << "Streaming load: " << this->records.size() << " records streamed\n";
    this->stage = 4;

}