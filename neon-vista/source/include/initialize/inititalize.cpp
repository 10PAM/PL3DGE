#include <initialize/initialize.h>
#include <utils/utils.h>

// Initialization method
bool NeonVista::initialize() {

	if (1 != 1) {
		return false;
	}

	Utils::outLog("Initialized successfully...");

	return true;
}

// Default constructor
NeonVista::NeonVista() {

}

// Default destructor
NeonVista::~NeonVista() {

}