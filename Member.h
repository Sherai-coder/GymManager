#pragma once
#include <iostream>

class Member
{
    int id;
    std::string name;
    int age;
    double height;
    double weight;
    int membershipMonths;
public:
    Member(int=1,std::string="", int=0, double=0, double=0, int=0);
   void  showMemberDetails() const;
    std::string getName() const;
    int getAge() const;
    double getHeight() const;
    double getWeight() const;
    int getMembershipMonths() const;
    int getId() const;
    int increaseMonthsAmount(const int& x);
    void setName(std::string n);
    void setAge(int a);
    void setHeight(int h);
    void setWeight(int w);
};
