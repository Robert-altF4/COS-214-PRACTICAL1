#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include <vector>;
#include <string>;
#include <iostream>;
#include <map>;


class Transformation {
    protected: 
        std::string name;
    public: 
        Transformation(std::string s);
        Transformation* clone();
        std::vector<std::string> apply(std::vector<std::string>);
        std::string getName();
        virtual ~Transformation();

};


#endif