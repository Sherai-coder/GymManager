#pragma once
#include <iostream>
#include <string>


std::string trim(const std::string& text);
int getInt(const std::string& massage,const int& minRange,const  int& maxRange);
std::string getWord(const std::string& message);
void pause();
double getDouble(const std::string& message, double zakresMin, double zakresMaks);
