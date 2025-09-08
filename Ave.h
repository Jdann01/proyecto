#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <random>
#include <algorithm>
#include "Animal.h"

using namespace std;

class Ave : public Animal{
public:
	Ave(string id) : Animal(id, "Ave", 1, 1, 2) {}
	string mostrarDescripcion()const override {
		return "Un tipode animal vertebrado que se caracteriza por tener plumas, alas y poner huevos. ";
	}

};

