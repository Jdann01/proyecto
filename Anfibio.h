#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <random>
#include <algorithm>
#include "Animal.h"

using namespace std;
class Anfibio : public Animal{
public:
	Anfibio(string id) : Animal(id, "Anfibio", 2, 1, 3) {}
	string mostrarDescripcion() const override {
		return "Animal vertebrado que puede vivir tanto en el agua como en la tierra, con piel húmeda.";
	}
};

