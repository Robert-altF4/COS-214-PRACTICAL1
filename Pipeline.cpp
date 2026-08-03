#include "Pipeline.h"

Pipeline::Pipeline(ConnectorFactory* x){
    this->factory = x;//takes ownership - responisble for cleaning up the memory
    this->stage = 0;
    this->records = std::vector<std::string>{};
    this->steps = std::vector<Transformation*>{};//maybe?
}

void Pipeline::addStep(Transformation* x){//responsivel for clearing mem 
    this->steps.push_back(x);
}

void Pipeline::run(){
    this->connect();
    this->extract();
    this->transform();
    this->load();
}

void Pipeline::connect(){
    Connector* created = this->factory->createConnector();
    std::cout << "Connecting to " + created->getSource() << std::endl;
    this->stage = 1;
    delete created;
}

void Pipeline::transform(){

    for(auto& i: this->steps){
        std::vector<std::string> result = i->apply(this->records);
        records = result;
    }

    this->stage = 3;

}

Pipeline::~Pipeline(){
    delete this->factory;

    for(auto& i: this->steps){
        delete i;
    }
}



//big gem

RunCheckpoint* Pipeline::createCheckpoint() {
    // Returns a new Memento containing the current state
    return new RunCheckpoint(this->stage, this->records);
}

void Pipeline::restore(RunCheckpoint* cp) {
    // Restores the state from the provided Memento
    this->stage = cp->getStage();
    this->records = cp->getRecords();
}