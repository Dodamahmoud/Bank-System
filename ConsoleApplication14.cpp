

#include <iostream>
#include "clsMainscreen.h"
#include "clsLoginScreen.h"

using namespace std;

int main()
{
	while (true) {

		if (!clsLoginScreen::Login()) {
			break;
		}
	}
	return 0;
}

