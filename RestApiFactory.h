#ifndef RESTAPIFACTORY_H
#define RESTAPIFACTORY_H

#include "ConnectorFactory.h"
#include "Connector.h"


class RestApiFactory: public ConnectorFactory{
    public:
        virtual Connector* createConnector();

};





#endif