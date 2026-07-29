#include "CsvConnector.h"

CsvConnector::CsvConnector(): Connector("csv"){
}

std::vector<std::string> CsvConnector::extract(){
    std::vector<std::string> r = {"CSV:x1", "CSV:x2", "CSV:x3", "CSV:x3"};
    return r;
}