#include "TransformationRegistry.h"
using namespace std;


void TransformationRegistry::registerStep(string s, Transformation* t)
{
    if (this->prototypes.count(s)>0)
    {
        delete prototypes[s];
    }
    prototypes[s] = t;
}

Transformation* TransformationRegistry::create(std::string s)
{
    auto it = this->prototypes.find(s); //https://www.codecademy.com/resources/docs/cpp/maps/find
    if (it != prototypes.end())
    {
        return it->second->clone();
    }

    return nullptr;
}

TransformationRegistry::~TransformationRegistry()
{
    for (auto i: this->prototypes)
    {
        delete i.second;
    }
}