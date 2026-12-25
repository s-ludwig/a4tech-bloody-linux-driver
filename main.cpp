#include <iostream>
#include "Mouse.h"

static const int KEEP = -1;

static void printCurrent(const char* name, int value) {
	std::cout << "Current " << name << ": ";
	if(value < 0)
		std::cout << "unknown" << std::endl;
	else
		std::cout << value << std::endl;
}

static bool applied(int result) {
	if(result < 0)
		std::cout << (result == -1 ? "Value out of range." : "Could not write to the mouse.") << std::endl;
	return result >= 0;
}

int main() {
	Mouse m;
	int address, level;
	m.init();
	do {
		m.listDevices();
		std::cout << "Enter device address: ";
		if(!(std::cin >> address))
			return 1;
	}while(!m.selectDevice(address));

	printCurrent("backlight level", m.getBackLightLevel());

	do {
		std::cout << "Select backlight level(0-3, -1 to keep):";
		if(!(std::cin >> level))
			return 1;
	}while(level != KEEP && !applied(m.setBackLightLevel(level)));

	if(m.supportsKeyResponse()) {
		int ms;
		printCurrent("key response (ms)", m.getKeyResponse());

		do {
			std::cout << "Select key response in ms(0-16, -1 to keep):";
			if(!(std::cin >> ms))
				return 1;
		}while(ms != KEEP && !applied(m.setKeyResponse(ms)));
	}

	return 0;
}
