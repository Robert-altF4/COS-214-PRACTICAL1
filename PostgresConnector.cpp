#include "PostgresConnector.h"

PostgresConnector::PostgresConnector(): Connector("postgres"){
}

std::vector<std::string> PostgresConnector::extract(){
    std::vector<std::string> r = {"PG:001", "PG:002", "PG:002", "PG:003"};
    return r;
}