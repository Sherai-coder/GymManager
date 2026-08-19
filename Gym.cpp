#include <iostream>
#include "Gym.h"
#include <sstream>

using namespace std;

void Gym::addMember(string n, int a,double h,double w, int m)
{
    for (const auto& member : members)
    {
        if(member->getName()==n)
        {
            return;
        }
    }
    members.push_back(make_unique<Member>(nextId,n,a,h,w,m));
    nextId++;
}

void Gym::showAllMembers() const
{
    for (const auto& member : members)
    {
        member->showMemberDetails();
    }
}

bool Gym::memberExists(const string& n) const
{
    for (const auto& member : members)
    {
        if(member->getName()==n)
        {
            return true;
        }
    }
    return false;
}

Member* Gym::findMemberById(const int& id)
{
    auto it = find_if(members.cbegin(), members.cend(), [&id] (const unique_ptr<Member>& a)
    {
        return a->getId()==id;
    });
    if(it!=members.cend())
    {
        return it->get();
    }
    return nullptr;
}

int Gym::getNextId() const
{
    return nextId;
}

int Gym::increaseMembershipMonths(const int& id,const int& x)
{
    auto it=findMemberById(id);
    if(it!=nullptr)
    {
        return it->increaseMonthsAmount(x);
    }
    return 0;
}

void Gym::removeMember(const int& id)
{
    auto it = findMemberIteratorById(id);
    if(it!=members.end())
    {
        members.erase(it);
    }
    return;
}
vector<unique_ptr<Member>>::iterator Gym::findMemberIteratorById(const int& id)
{
    for (auto it=members.begin(); it!=members.end(); ++it)
    {
        if(it->get()->getId()==id)
        {
            return it;
        }
    }
    return members.end();
}

bool Gym::isEmpty() const
{
    return members.empty();
}

bool Gym::saveToFile(string filename) const
{
    ofstream plik(filename);
    if(!plik)
    {
        return false;
    }
    plik<<nextId<<'\n';
    for (const auto& member : members)
    {
        plik<<member->getId()<<"|"<<
            member->getName()<<"|"<<
            member->getAge()<<"|"<<
            member->getHeight()<<"|"<<
            member->getWeight()<<"|"<<
            member->getMembershipMonths()<<endl;
    }
    return true;
}
bool Gym::loadFromFile(string filename)
{
    ifstream plik(filename);
    if(!plik)
    {
        nextId=1;
        return true;
    }
    string firstLine;
    string line;
    if(!getline(plik,firstLine))
    {
        nextId=1;
        return false;
    }
    nextId=stoi(firstLine);
    while(getline(plik,line))
    {
        string idStr, nameStr, ageStr, heightStr, weightStr, membershipmonthsStr;
        stringstream ss(line);
        getline(ss,idStr,'|');
        getline(ss,nameStr,'|');
        getline(ss,ageStr,'|');
        getline(ss,heightStr,'|');
        getline(ss,weightStr,'|');
        getline(ss,membershipmonthsStr);
        int id=stoi(idStr);
        int age=stoi(ageStr);
        double height=stod(heightStr);
        double weight=stod(weightStr);
        int membershipMonths=stoi(membershipmonthsStr);
        members.push_back(make_unique<Member>(id,nameStr,age,height,weight,membershipMonths));
    }
    return true;
}
int Gym::getId() const
{
    return nextId;
}

vector<const Member*> Gym::sortMembersByName() const
{
    vector<const Member*> sorted;
    for (const auto& member : members)
    {
        sorted.push_back(member.get());
    }
    sort(sorted.begin(), sorted.end(), [] (const Member* a, const Member* b)
    {
        return a->getName()<b->getName();
    });
    return sorted;
}
vector<const Member*> Gym::sortMembersBy(string wayOfSort) const
{
    vector<const Member*> sorted;
    transform(wayOfSort.begin(), wayOfSort.end(), wayOfSort.begin(),[] (char c)
    {
        return tolower(c);
    });
    for (const auto& member : members)
    {
        sorted.push_back(member.get());
    }
    unordered_map<string,function<bool(const Member*, const Member*)>> comparator;

    comparator["name"]= [] (const Member* a, const Member* b)
    {
        return a->getName()<b->getName();
    };
    comparator["age"]=[] (const Member* a, const Member* b)
    {
        return a->getAge()< b->getAge();
    };
    comparator["height"]=[](const Member* a, const Member* b)
    {
        return a->getHeight()<b->getHeight();
    };
    comparator["weight"]=[](const Member* a, const Member* b)
    {
        return a->getWeight()<b->getWeight();
    };
    auto it = comparator.find(wayOfSort);
    if(it==comparator.end())
    {
        return {};
    }
    sort(sorted.begin(), sorted.end(),it->second);
    return sorted;
}

double Gym::averageAgeOfMembers() const
{
    double sum=0;
    if(members.empty())
    {
        cerr<<"There is no members."<<endl;
        return 0;
    }
    sum=accumulate(members.begin(), members.end(), 0.0,  [] (double sum, const unique_ptr<Member>& a)
    {
        return sum+a->getAge();
    });
    return sum/members.size();
}

const Member* Gym::youngestMember() const
{
    return findMember([] (const auto& a, const auto& b)
    {
        return a->getAge()>b->getAge();
    });
}

const Member* Gym::oldestMember() const
{
    return findMember([] (const auto & a, const auto& b)
    {
        return a->getAge()<b->getAge();
    });
}

double Gym::averageWeight() const
{
    if(members.empty())
    {
        return 0.0;
    }
    double allWeight=accumulate(members.begin(), members.end(),0.0, [] (double allWeight,const unique_ptr<Member>& a)
    {
        return allWeight+a->getWeight();
    });
    return allWeight/members.size();
}

double Gym::averageHeight() const
{
    if(members.empty())
    {
        return 0.0;
    }
    double allHeight=accumulate(members.begin(), members.end(), 0.0, [] (double allHeight, const unique_ptr<Member>& a)
    {
        return allHeight+a->getHeight();
    });
    return allHeight/members.size();
}

const Member* Gym::memberWithLongestMembership() const
{
    return findMember([] (const auto& a, const auto& b)
    {
        return a->getMembershipMonths()<b->getMembershipMonths();
    });
}

const Member* Gym::memberWithShortestMembership() const
{
    if(members.empty())
    {
        return nullptr;
    }
    auto it = min_element(members.begin(), members.end(), [] (const unique_ptr<Member>&a, const unique_ptr<Member>&b)
    {
        return a->getMembershipMonths()<b->getMembershipMonths();
    });
    return it->get();
}

int Gym::findAdults() const
{
    if(members.empty())
    {
        return 0;
    }
    int adultsNumber=count_if(members.begin(), members.end(), [] (const unique_ptr<Member>& a)
    {
        return a->getAge()>30;
    });
    return adultsNumber;
}
int Gym::countAllSeniors() const
{
    return countMembersBy([] (const auto& a)
                          {
                              return a->getAge()>=40;
                          });
}
int Gym::countAllChildrens() const
{
    return countMembersBy([](const auto& a)
                          {
                              return a->getAge()<18;
                          });
}
int Gym::countOverWeight() const
{
    if(members.empty())
    {
        return 0;
    }
    int overWeightMembersNumber=count_if(members.begin(), members.end(),[](const unique_ptr<Member>&a)
    {
        return (a->getWeight()/(a->getHeight()*a->getHeight()))>25;
    });
    return overWeightMembersNumber;
}

const Member* Gym::findFirstOlderThan(int age) const
{
    if(members.empty())
    {
        return nullptr;
    }
    auto it = find_if(members.begin(), members.end(), [&age] (const unique_ptr<Member>&a)
    {
        return a->getAge()>age;
    });
    if(it!=members.end()) return it->get();
    else return nullptr;

}

vector<const Member*> Gym::showOlderThan(int age) const
{
    vector<const Member*> results;
    for (const auto& member : members)
    {
        if(member->getAge()>=age)
        {
            results.push_back(member.get());
        }
    }
    return results;
}

vector<const Member*> Gym::allMembers() const
{
    vector<const Member*> results;
    transform(members.begin(), members.end(), back_inserter(results), [] (const unique_ptr<Member>& a)
    {
        return a.get();
    });
    return results;
}

void Gym::removeMemberWithMembershipShorterThan(int x)
{
    auto it = remove_if(members.begin(), members.end(), [x] (const unique_ptr<Member>& a)
    {
        return a->getMembershipMonths()<x;
    });
    members.erase(it,members.end());
}

bool Gym::areAllMembersAdults() const
{
    return all_of(members.begin(), members.end(),[] (const auto& member)
    {
        return member->getAge()>=18;
    });
}
bool Gym::hasNoMinors() const
{
    return none_of(members.begin(), members.end(), [] (const auto& member)
    {
        return member->getAge()<18;
    });
}

optional<int> Gym::findMemberAgeById(int id) const
{
    auto it = find_if(members.begin(), members.end(),[id] (const auto& member)
    {
        return (member->getId()==id);
    });
    if(it!=members.end())
    {
        return (*it)->getAge();
    }
    else return nullopt;
}

vector<const Member*> Gym::findMembersWithLongestMemberships() const
{
    if(members.empty())
    {
        return {};
    }
    auto it = max_element(members.begin(), members.end(), [] (const auto& a, const auto& b)
    {
        return a->getMembershipMonths()<b->getMembershipMonths();
    });
    int maxAmount = (*it)->getMembershipMonths();
    vector<const Member*> result;
    for (const auto& member : members)
    {
        if(member->getMembershipMonths()==maxAmount)
        {
            result.push_back(member.get());
        }
    }
    return result;
}

vector<const Member*> Gym::findOldestMembers() const
{
    if(members.empty())
    {
        return {};
    }
    auto it = max_element(members.begin(), members.end(),[] (const auto & a, const auto& b)
    {
        return a->getAge() < b->getAge();
    });
    int maxAge=(*it)->getAge();
    vector<const Member*> result;
    for (const auto& member : members)
    {
        if(member->getAge()==maxAge)
        {
            result.push_back(member.get());
        }
    }
    return result;
}

vector <const Member*> Gym::findOldestMembersTemplate() const
{
    return  findMembersWithMaksimum([](const auto& a)
    {
        return a->getAge();
    });
}

vector<const Member*> Gym::findHeaviestMembersTemplate() const
{
    return findMembersWithMaksimum([](const auto& a)
                                   {
                                       return a->getWeight();
                                   });
}
vector<const Member*> Gym::findMembersWithLongestMembership() const
{
    return findMembersWithMaksimum([](const auto& a)
                                   {
                                      return a->getMembershipMonths();
                                   });
}

int Gym::countAllAdults() const
{
    return countMembersBy([] (const unique_ptr<Member>& a)
                                 {
                                     return a->getAge()>=18;
                            });
}



bool Gym::isAnyMemberChild() const
{
    return any_of(members.begin(), members.end(), [] (const auto& a)
                  {
                      return a->getAge()<18;
                  });
}

vector<const Member*> Gym::findMembersWithWeightAbove(double weight) const
{
    vector<const Member*> result;
    vector<const Member*> finalResult;
    for (const auto& member : members)
    {
        result.push_back(member.get());
    }
    copy_if(result.begin(), result.end(),back_inserter(finalResult),[&weight] (const auto& a)
                        {
                            return a->getWeight()>weight;
                        });
    return finalResult;
}

double Gym::averageWeightOfAdults() const
{
    vector<const Member*> adults;
    for (const auto& member : members)
    {
        if(member->getAge()>=18)
        {
            adults.push_back(member.get());
        }
    }
    if(adults.empty())
    {
        return 0.0;
    }
    double weight = accumulate(adults.begin(), adults.end(), 0.0, [] (double weight,const auto& a)
                               {
                                       return weight+a->getWeight();
                               });

    return weight/static_cast<double>(adults.size());
}

vector<const Member*> Gym::allAdults() const
{
    vector<const Member*> adults;
    for (const auto& member : members)
    {
        if(member->getAge()>=18)
        {
            adults.push_back(member.get());
        }
    }
    return adults;
}

const Member* Gym::heaviestAdult() const
{
    vector<const Member*> adults = allAdults();
    if(adults.empty())
    {
        return nullptr;
    }
    auto it = max_element(adults.begin(), adults.end(),[] (const auto& a, const auto& b)
                          {
                              return a->getWeight()<b->getWeight();
                          });

    return *it;
}

const Member* Gym::findFirstAdultHavierThan(double weight) const
{
    vector<const Member*> adults = allAdults();
    if(adults.empty())
    {
        return nullptr;
    }
    auto it = find_if(adults.begin(), adults.end(),[weight] (const auto& a)
                      {
                          return a->getWeight()>weight;
                      });
    if(it==adults.end())
    {
        return nullptr;
    }
    return *it;
}
