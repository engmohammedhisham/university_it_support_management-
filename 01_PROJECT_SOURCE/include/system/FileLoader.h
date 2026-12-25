#pragma once
#include <string>
using namespace std;
class Organizer;
class FileLoader{
public:
    bool load(const string& fileName, Organizer& organizer);
};
