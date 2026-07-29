#ifndef CSVCONNECTOR_H
#define CSVCONNECTOR_H

#include "Connector.h"

class CsvConnector : public Connector{
    public:
        virtual std::vector<std::string> extract();
        CsvConnector();

};






#endif