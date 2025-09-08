#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <random>
#include <algorithm>
#include "Animal.h"

using namespace std;
class Pez : public Animal{
public:
	Pez(string id) : Animal(id, "Pez", 1, 1, 2) {}
	string mostrarDescripcion() const override{
		return "Animal acuático vertebrado, con branquias para respirar y aletas para moverse.";
	}
};

