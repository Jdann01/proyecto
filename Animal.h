#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <random>
#include <algorithm>

using namespace std;

class Animal{
protected:
	string idUnico;
	string tipoAnimal;
	bool vivo;
	bool enfermo;
	bool desnutrido;
	int unidadesComidaRequeridas;
	int precio;
	int diasCuidadosCrias;
	int unidadesComidaRequeridaCrias;

public:
	Animal(string id, string tipo, int comidaReq, int diasCrias, int comidaCrias)
		:idUnico(id), tipoAnimal(tipo), vivo(true), desnutrido(false), enfermo(false), unidadesComidaRequeridas(comidaReq), diasCuidadosCrias(diasCrias), unidadesComidaRequeridaCrias(comidaCrias) {
		random_device rd;
		mt19937 gen(rd());
		uniform_int_distribution<> distrib(100, 1000);
		precio = distrib(gen);
	}

	~Animal() = default;

	virtual string mostrarDescripcion() const = 0;
	string getIdUnico() const { return idUnico; }
	string getTipoAnimal() const { return tipoAnimal; }
	bool estaVivo() const { return vivo; }
	bool estaDesnutrido() const { return desnutrido; }
	bool estaEnfermo() const { return enfermo; }
	int getUnidadesComidaRequeridas() const { return unidadesComidaRequeridas; }
	int getPrecio() const { return precio; }
	int getDiasCuidadosCrias() const { return diasCuidadosCrias; }
	int getUnidadesComidaRequeridaCrias() const { return unidadesComidaRequeridaCrias; }

	void setVivo(bool estado) { vivo = estado; }
	void setDesnutrido(bool estado) { desnutrido = estado; }
	void setEnfermo(bool estado) { enfermo = estado; }

	void alimentar(int cantidadComida) {
		if (!vivo) return;

		if (cantidadComida >= unidadesComidaRequeridas) {
			if (desnutrido) {
				if (cantidadComida >= (unidadesComidaRequeridas * 4)) {
					desnutrido = false;
					cout << " - " << tipoAnimal << "  " << idUnico << "Se ha recuperado de la desnutricion" << endl;
				}
				else {
					cout << "  - " << tipoAnimal << " " << idUnico << " sigue desnutrido a pesar de recibir comida." <<endl;
				}
			}
			else {
				cout << "  - " << tipoAnimal << " " << idUnico << " esta nutrido." <<endl;
			}
		}
		else {
			if (desnutrido) {
				vivo = false;
				cout << "  - " << tipoAnimal << " " << idUnico << " ha muerto por desnutricion." <<endl;
			}
			else {
				desnutrido = true;
				cout << "  - " << tipoAnimal << " " << idUnico << " ha pasado a estado de desnutricion." <<endl;
			}
		}
	}
};

