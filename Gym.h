#pragma once
#include <iostream>
#include "Member.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <fstream>
#include <map>
#include <numeric>
#include <optional>
#include <functional>


class Gym
{
    std::vector<std::unique_ptr<Member>> members;
    int nextId=1;
public:
    void addMember(std::string n, int a, double h, double w, int m);
    void showAllMembers() const;
    bool memberExists(const std::string& n) const;
    Member* findMemberById(const int& id);
    int getNextId() const;
    int increaseMembershipMonths(const int& id,const int& x);
    void removeMember(const int& id);
    std::vector<std::unique_ptr<Member>>::iterator findMemberIteratorById(const int &id);
    bool isEmpty() const;
    bool saveToFile(std::string filename) const;
    bool loadFromFile(std::string filename) ;
    int getId() const;
    std::vector<const Member*> sortMembersByName() const;
    std::vector<const Member*> sortMembersBy(std::string wayOfSort) const;
    double averageAgeOfMembers() const;
    const Member* youngestMember() const;
    const Member* oldestMember() const;
    double averageWeight() const;
    double averageHeight() const;
    const Member* memberWithLongestMembership() const;
    const Member* memberWithShortestMembership() const;
    bool areAllMembersAdults() const;
    bool isAnyMemberChild() const;
    int findAdults() const;
    int countAllAdults() const;
    int countAllSeniors() const;
    int countAllChildrens() const;
    int countOverWeight() const;
    const Member* findFirstOlderThan(int age) const;
    std::vector<const Member*> showOlderThan(int age) const;
    std::vector<const Member*> allMembers() const;
    void removeMemberWithMembershipShorterThan(int x);
    bool hasNoMinors() const;
    std::optional<int> findMemberAgeById(int id) const;
    template <typename Compare>
    const Member* findMember(Compare compare) const ;
    std::vector<const Member*> findMembersWithLongestMemberships() const;
    std::vector<const Member*> findOldestMembers() const;
    template <typename Getter>
    std::vector<const Member*> findMembersWithMaksimum(Getter getter) const;
    std::vector <const Member*> findOldestMembersTemplate() const;
    std::vector< const Member*> findHeaviestMembersTemplate() const;
    std::vector<const Member*> findMembersWithLongestMembership() const;
    template <typename Predicate>
    int countMembersBy(Predicate predicate) const;
    std::vector<const Member*> findMembersWithWeightAbove(double weight) const;
    double averageWeightOfAdults() const;
    std::vector<const Member*> allAdults() const;
    const Member* heaviestAdult() const;
    const Member* findFirstAdultHavierThan(double weight) const;

};

template <typename Compare>
const Member* Gym::findMember(Compare compare) const
{
    if(members.empty())
    {
        return nullptr;
    }
    auto it = max_element(members.begin(), members.end(), compare );
    return it->get();
}

template <typename Getter>
std::vector<const Member*> Gym::findMembersWithMaksimum(Getter getter) const
{
    if(members.empty())
    {
        return {};
    }
    auto it = max_element(members.begin(), members.end(),[&getter] (const auto& a, const auto& b)
    {
        return getter(a)< getter(b);
    });
    auto maxValue=getter(*it);
    std::vector<const Member*> result;
    if(it!=members.end())
    {
        for (const auto& member : members)
        {
            if(getter(member)==maxValue)
            {
                result.push_back(member.get());
            }
        }
    }
    return result;
}

template <typename Predicate>
int Gym::countMembersBy(Predicate predicate) const
{
    return count_if(members.begin(), members.end(),predicate);
}
