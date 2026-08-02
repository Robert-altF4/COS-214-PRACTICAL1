#ifndef RESTAPICONNECTOR_H
#define RESTAPICONNECTOR_H

#include "Connector.h"

class RestApiConnector : public Connector {
    public:
        virtual std::vector<std::string> extract();
        RestApiConnector();

};






#endif