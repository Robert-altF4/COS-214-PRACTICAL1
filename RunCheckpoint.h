#ifndef RUNCHECKPOINT_H
#define RUNCHECKPOINT_H

#include <string>
#include <vector>


class RunCheckpoint{
    public:
        RunCheckpoint(int, std::vector<std::string>);
        int getStage();
        std::vector<std::string> getRecords();
        //friend class Pipeline;
    
    private:
        int stage;
        std::vector<std::string> records;

};










#endif