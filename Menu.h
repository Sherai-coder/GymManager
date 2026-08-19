#include <iostream>
#include "Gym.h"


enum class MainMenuOption
{
    AddMember=1,
    ShowAllMembers,
    SortMembersByName,
    FindMemberById,
    AverageAgeOfMembers,
    ShowYoungestMember,
    ShowOldestMember,
    RemoveMembersWithMembershipShorterThan,
    ShowMemberWithLongestMembership,
    ShowMembersWithLongestMemberships,
    ShowHowManyAdults,
    ShowMembersWithWeightAbove,
    ShowAverageWeightOfAdults,
    CountMembersBy,
    Exit
};
enum class CountMembersMenu
{
    Adults=1,
    Seniors,
    Childrens
};
enum class MemberMenuOption
{
    AddWorkout=1,
    AddMembership,
    RemoveMember,
    EditMemberDetails,
    ReturnToMenu
};
enum class EditMember
{
    SetName=1,
    SetAge,
    SetHeight,
    SetWeight,
    ReturnToMenu
};

class Menu
{
    Gym& gym;
    void mainMenu();
    void memberMenu(Member* member);
public:
    Menu(Gym& gym);
    void run();
};
