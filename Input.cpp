#include <iostream>
#include "Input.h"
#include <conio.h>

using namespace std;
std::string trim(const std::string& text)
{
    std::string nowy="";
    int start=0;
    int finish=0;
    for (size_t i=0; i<text.size(); i++)
    {

        if(!isspace(text[i]))
        {
            start=i;
            break;
        }
    }
    for (size_t i=text.size()-1; i>start; i--)
    {
        if(!isspace(text[i]))
        {
            finish=i;
            break;
        }
    }
    int drugaZmienna = finish-start+1;
    nowy=text.substr(start,drugaZmienna);
    return nowy;
}

int getInt(const std::string& massage,const int& minRange,const  int& maxRange)
{
    while(true)
    {
        int value;
        cout<<massage;
        cin>>value;
        if(!cin.fail())
        {
            if(value>=minRange && value<=maxRange) return value;
        }
        cout<<"Invalid output. Try again. "<<endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
}


string getWord(const string& message)
{
    while(true)
    {
        string word;
        cout<<message;
        bool isValid=true;
        cin>>word;
        for (int i=0; i<word.size(); ++i)
        {
            if(!isalpha(word[i]))
            {
                isValid= false ;
                break;
            }

        }
        if(!isValid) cout<<"Invalid output. Try again."<<endl;
        else return word;
    }
}
void pause()
{
    cout<<"Press any key to continue.";
    getch();
    system("cls");
}

double getDouble(const string& message, double zakresMin, double zakresMaks)
{
    while(true)
    {
        double value;
        cout<<message;
        cin>>value;
        if(!cin.fail())
        {
            if(value>=zakresMin && value<=zakresMaks) return value;
        }
        cout<<"Invalid output. Try again. "<<endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
}
