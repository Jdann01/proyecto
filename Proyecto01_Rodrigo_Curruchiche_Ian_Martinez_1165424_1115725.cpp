#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <random>
#include <algorithm>
#include "Animal.h"
#include "Pez.h"
#include "Reptil.h"
#include "Anfibio.h"
#include "Mamifero.h"
#include "Ave.h"
#include "Zoologico.h"

using namespace std;

int main(){
	srand(time(0));

	Zoologico miZoo;
	miZoo.configurarZoologico();
	miZoo.iniciarSimulacion();

	cout << "\nSimulacion del zoologico finalizada." << endl;

	return 0;
}