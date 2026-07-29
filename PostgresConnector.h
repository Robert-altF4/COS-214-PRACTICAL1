#ifndef POSTGRESCONNECTOR_H
#define POSTGRESCONNECTOR_H

#include "Connector.h"

class PostgresConnector : public Connector{
    public:
        virtual std::vector<std::string> extract();
        PostgresConnector();

};






#endif