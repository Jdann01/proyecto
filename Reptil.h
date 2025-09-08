#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <random>
#include <algorithm>
#include "Animal.h"

using namespace std;
class Reptil : public Animal{
public:
	Reptil(string id) : Animal(id, "Reptil", 3, 2, 2) {}
	string mostrarDescripcion() const override {
		return "Animal vertebrado de sangre fría, con escamas o placas, que se arrastra o repta.";
	}
};

