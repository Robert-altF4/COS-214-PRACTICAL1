#ifndef CSVFACTORY_H
#define CSVFACTORY_H

#include "ConnectorFactory.h"
#include "Connector.h"


class CsvFactory: public ConnectorFactory{
    public:
        virtual Connector* createConnector();

};





#endif