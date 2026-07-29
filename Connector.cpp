#include "Connector.h"

Connector::Connector(std::string T){
    this->source = T;
}

std::string Connector::getSource(){
    return this->source;
}

Connector::~Connector(){
    
}