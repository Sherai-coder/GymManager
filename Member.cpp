#include <iostream>
#include "Member.h"
#include <stdexcept>

using namespace std;

Member::Member(int i,string n, int a, double h, double w, int m) :id(i), name(n), age(a), height(h), weight(w), membershipMonths(m)
{

}
int Member::getId() const
{
    return id;
}
void Member::showMemberDetails() const
{
    cout<<"Id: "<<id<<" Name: "<<name<<" age: "<<age<<" height: "<<height<<" weight: "<<weight<<" months membership: "<<membershipMonths<<endl;
}
string Member::getName() const
{
    return name;
}
int Member::getAge() const
{
    return age;
}
double Member::getHeight() const
{
    return height;
}
double Member::getWeight() const
{
    return weight;
}
int Member::getMembershipMonths() const
{
    return membershipMonths;
}
int Member::increaseMonthsAmount(const int& x)
{
    return membershipMonths+=x;
}

void Member::setName(string n)
{
    name=n;
}
void Member::setAge(int a)
{
    if (a<12 || a>110)
    {
        throw std::invalid_argument("Age must be beetwen 12 to 110.");
    }
    age=a;
}
void Member::setHeight(int h)
{
    height = h;
}
void Member::setWeight(int w)
{
    if(w<50 || w>120)
    {
        throw std::invalid_argument("Weight must be beetwen 50 to 120.");
    }
    weight=w;
}
