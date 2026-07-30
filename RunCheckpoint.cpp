#include "RunCheckpoint.h"
using namespace std;

RunCheckpoint::RunCheckpoint(int i, vector<string> s)
{
    this->stage = i;
    this->records = s;
}

int RunCheckpoint::getStage()
{
    return this->stage;
}

vector<string> RunCheckpoint::getRecords()
{
    return this->records;
}