#ifndef POSTGRESFACTORY_H
#define POSTGRESFACTORY_H

#include "ConnectorFactory.h"
#include "Connector.h"


class PostgresFactory: public ConnectorFactory{
    public:
        virtual Connector* createConnector();

};





#endif