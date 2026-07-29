#include "RestApiConnector.h"

RestApiConnector::RestApiConnector(): Connector("restapi"){
}

std::vector<std::string> RestApiConnector::extract(){
    std::vector<std::string> r = {"API:44", "API:45", "API:45"};
    return r;
}