#include "Transformation.h"
using namespace std;

Transformation::Transformation(string name)
{
    this->name = name;
}

string Transformation::getName()
{
    return this->name;
}

Transformation::~Transformation() {}

DeduplicateStep::DeduplicateStep() : Transformation("dedup") {}

AggregationByRegionStep::AggregationByRegionStep() : Transformation("aggregate") {}

//use default copy construct for copies
//since no pointers the shallow and deep copy are the same
Transformation* DeduplicateStep::clone() 
{
    return new DeduplicateStep(*this); 
}

Transformation* AggregationByRegionStep::clone() 
{
    return new AggregationByRegionStep(*this); 
}

vector<string> AggregationByRegionStep::apply(vector<string> records) 
{
    int count = records.size();
    vector<string> output;
    output.push_back("COUNT="+count);
    return output;
    
}

vector<string> DeduplicateStep::apply(vector<string> records) 
{
    if (records.size() <= 1)
    {
        return records;
    }
    
    vector<string> n_records;
    n_records.push_back(records[0]);
    int initial = 0;
    for (size_t i = 1; i<records.size(); i++)
    {
        if (records[i] != n_records[initial])
        {
            n_records.push_back(records[i]);
            initial++;
        }
    }
    return n_records;
}

