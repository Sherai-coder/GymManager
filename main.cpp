#include <iostream>
#include "Gym.h"
#include "Menu.h"
#include <conio.h>
#include <limits>
#include <algorithm>
using namespace std;

Gym pucketGym;
Menu menu(pucketGym);

int main()
{
    menu.run();

    return 0;
}

