#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <random>
#include <algorithm>
#include "Animal.h"

using namespace std;
class Mamifero : public Animal{
public:
	Mamifero(string id) : Animal(id, "Mamifero", 5, 3, 7) {}
	string mostrarDescripcion() const override {
		return "Animal vertebrado de sangre caliente, con pelo o pelaje, que aumenta a sus crias.";
	}
};

