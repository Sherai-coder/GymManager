#include <iostream>
#include "Menu.h"
#include "Input.h"
using namespace std;

Menu::Menu(Gym& gym) : gym(gym)
{

}

void Menu::run()
{
    if(!gym.loadFromFile("dane.txt"))
    {
        cerr<<"Failed to open the file."<<endl;
        return ;
    }
    mainMenu();
    if(!gym.saveToFile("dane.txt"))
    {
        cerr<<"Data was not saved to file."<<endl;
        return;
    }
}
void Menu::mainMenu()
{

    bool running = true;
    MainMenuOption choice = MainMenuOption::Exit;
    while(running)
    {
        string name="";
        int id=0;
        int age=0;
        double height=0;
        double weight=0;
        int membershipPeriod=0;
        cout<<"1. Add member."<<endl;
        cout<<"2. Show all members. "<<endl;
        cout<<"3. Sort members by: "<<endl;
        cout<<"4. Find member by id. "<<endl;
        cout<<"5. Average age of members. "<<endl;
        cout<<"6. Show youngest member."<<endl;
        cout<<"7. Show oldest member."<<endl;
        cout<<"8. Remove member with membership shorter than."<<endl;
        cout<<"9. Show Member with longest membership."<<endl;
        cout<<"10. Show Members with longest memberships."<<endl;
        cout<<"11. Show how many adults we have in gym."<<endl;
        cout<<"12. Show members with weight above."<<endl;
        cout<<"13. Show average weight of adults."<<endl;
        cout<<"14. Count members by."<<endl;
        cout<<"15. Exit"<<endl;
        choice=static_cast<MainMenuOption>(getInt("Choose: ", 1, 15));
        switch(choice)
        {
        case MainMenuOption::AddMember:
        {
            name = getWord("Enter name: ");
            if(!gym.memberExists(name))
            {
                age = getInt("Enter age: ",12,110);
                height=getDouble("Enter height: ",130,200);
                weight=getDouble("Enter weight: ",50,120);
                membershipPeriod = getInt("Add Membership period: ",1,60);
                cout<<"Your id: "<<gym.getId()<<endl;
                gym.addMember(name,age,height,weight,membershipPeriod);
            }
            else cout<<"There is already such member."<<endl;
            pause();
            break;
        }
        case MainMenuOption::ShowAllMembers:
        {
            if(gym.isEmpty())
            {
                cerr<<"There is no fighters added to gym."<<endl;
            }
            else
            {
                gym.showAllMembers();
            }
            pause();
            break;
        }
        case MainMenuOption::SortMembersByName:
        {
            if(gym.isEmpty())
            {
                cerr<<"There is no fighters added to gym."<<endl;
            }
            else
            {
                string wayOfSort="";
                cout<<"How would you like to sort members: "<<endl;
                cout<<"1.By name."<<endl;
                cout<<"2.By age."<<endl;
                cout<<"3.By height."<<endl;
                cout<<"4.By weight."<<endl;
                wayOfSort=getWord("Choose: ");
                vector<const Member*> sorted=gym.sortMembersBy(wayOfSort);
                for(const auto& member : sorted)
                {
                    cout<<member->getName()<<" ";
                }
            }
            pause();
            break;
        }
        case MainMenuOption::FindMemberById:
        {
            id = getInt("Enter id: ", 1, numeric_limits<int>::max());
            auto memberPtr = gym.findMemberById(id);
            if(memberPtr!=nullptr)
            {
                memberMenu(memberPtr);
            }
            else cout<<"There is no such member."<<endl;
            system("cls");
            break;

        }
        case MainMenuOption::AverageAgeOfMembers:
        {
            cout<<gym.averageAgeOfMembers();
            pause();
            break;

        }
        case MainMenuOption::ShowYoungestMember:
        {
            auto it = gym.youngestMember();
            if(it!=nullptr)
            {
                it->showMemberDetails();
            }
            else cerr<<"Error."<<endl;
            pause();
            break;
        }
        case MainMenuOption::ShowOldestMember:
        {
            auto it = gym.oldestMember();
            if(it!=nullptr)
            {
                it->showMemberDetails();
            }
            else cerr<<"Error."<<endl;
            pause();
            break;
        }
        case MainMenuOption::RemoveMembersWithMembershipShorterThan:
        {
            int x;
            cout<<"Below how many months of membership you want to remove members?";
            cin>>x;
            gym.removeMemberWithMembershipShorterThan(x);
            pause();
            break;
        }
        case MainMenuOption::ShowMemberWithLongestMembership:
        {
            auto it = gym.memberWithLongestMembership();
            if(it!=nullptr)
            {
                it->showMemberDetails();
            }
            else cerr<<"Error"<<endl;
            pause();
            break;
        }
        case MainMenuOption::ShowMembersWithLongestMemberships:
        {
            vector<const Member*> results= gym.findMembersWithLongestMemberships();
            if(!results.empty())
            {
                for(const auto & i : results)
                {
                    i->showMemberDetails();
                }
            }
            else cerr<<"Error"<<endl;
            pause();
            break;
        }
        case MainMenuOption::ShowHowManyAdults:
        {
            int amount=gym.countAllAdults();
            cout<<amount<<endl;
            pause();
            break;

        }
        case MainMenuOption::ShowMembersWithWeightAbove:
        {
            double tempWeight=getDouble("Above which weight do you want to see members: ",50.0,120.0);
            std::vector<const Member*> result = gym.findMembersWithWeightAbove(tempWeight);
            if(!result.empty())
            {
                for(const auto& r : result)
                {
                    r->showMemberDetails();
                }
            }
            else cerr<<"There is no members above this weight."<<endl;
            pause();
            break;

        }
        case MainMenuOption::ShowAverageWeightOfAdults:
        {
            double average=gym.averageWeightOfAdults();
            cout<<"Average weight of adults is: "<<average;
            pause();
            break;

        }
        case MainMenuOption::CountMembersBy:
        {
            CountMembersMenu x = static_cast<CountMembersMenu>(getInt("How would you like to count members: ",1,3));
            switch(x)
            {
            case CountMembersMenu::Adults:
            {
                cout<<gym.countAllAdults();
                pause();
                break;
            }
            case CountMembersMenu::Seniors:
            {
                cout<<gym.countAllSeniors();
                pause();
                break;
            }
            case CountMembersMenu::Childrens:
                cout<<gym.countAllChildrens();
                pause();
                break;
            }
            break;
        }
        case MainMenuOption::Exit:
        {
            cout<<"Goodbye."<<endl;
            pause();
            running=false;
            break;

        }
        }
    }


}

void Menu::memberMenu(Member* member)
{
    member->showMemberDetails();
    bool running = true;
    MemberMenuOption choice = MemberMenuOption::ReturnToMenu;
    while(running)
    {
        cout<<"What would you like to do?"<<endl;
        cout<<"1. Add workout."<<endl;
        cout<<"2. Add membership."<<endl;
        cout<<"3. Remove member."<<endl;
        cout<<"4. Edit member details. "<<endl;
        cout<<"5. Return to menu."<<endl;
        choice = static_cast<MemberMenuOption> (getInt("Choose: ", 1, 5));
        system("cls");
        switch(choice)
        {
        case MemberMenuOption::AddWorkout:
        {
            string nameOfWorkout="";
            nameOfWorkout = getWord("What kind of workout would you add: ");
            pause();
            break;
        }
        case MemberMenuOption::AddMembership:
        {
            int months=0;
            months=getInt("How many months would you like to add to your membership: ",1,76);
            member->increaseMonthsAmount(months);
            pause();
            break;
        }
        case MemberMenuOption::RemoveMember:
        {
            gym.removeMember(member->getId());
            pause();
            break;
        }
        case MemberMenuOption::EditMemberDetails:
        {
            cout<<"Choose from the following options: "<<endl;
            cout<<"1. Set name."<<endl;
            cout<<"2. Set age."<<endl;
            cout<<"3. Set height."<<endl;
            cout<<"4. Set weight."<<endl;
            cout<<"5. Return to main menu."<<endl;
            EditMember option = static_cast<EditMember>(getInt("Choose: ", 1, 5));
            system("cls");
            switch(option)
            {
            case EditMember::SetName:
            {
                member->setName(getWord("Enter new name: "));
                pause();
                break;
            }
            case EditMember::SetAge:
            {
                try
                {
                    member->setAge(getInt("set age: ",1,120));
                }
                catch(const std::invalid_argument& e)
                {
                    cout<<"Error: "<<e.what()<<endl;
                }
                pause();
                break;
            }
            case EditMember::SetHeight:
            {
                member->setHeight(getInt("Enter new height: ", 130,200));
                pause();
                break;
            }
            case EditMember::SetWeight:
            {
                try
                {
                    member->setWeight(getInt("Enter new weight: ", 1,200));
                }
                catch(const std::invalid_argument& e)
                {
                    cout<<"Error: "<<e.what()<<endl;
                }
                pause();
                break;
            }
            case EditMember::ReturnToMenu:
            {
                cout<<"Return to menu."<<endl;
                pause();
                break;
            }
            }
         break;
        }
        case MemberMenuOption::ReturnToMenu:
        {
            running=false;
            system("cls");
            break;

        }
        }
    }
}
