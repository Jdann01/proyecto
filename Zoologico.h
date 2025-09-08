#pragma once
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

using namespace std;

struct Habitat {
	string idUnico;
	string tipo;
	vector<unique_ptr<Animal>> animalesAsignados;

	Habitat(string id, string t) : idUnico(id), tipo(t) {}
	bool esAnimalPermitido(const string& tipoAnimal) const {
		if (tipo == "Aviario" && tipoAnimal == "Ave") return true;
		if (tipo == "Acuario" && tipoAnimal == "Pez") return true;
		if (tipo == "Laguna" && (tipoAnimal == "Anfibio" || tipoAnimal == "Reptil" || tipoAnimal == "Pez")) return true;
		if (tipo == "Bosque" && (tipoAnimal == "Mamífero" || tipoAnimal == "Reptil")) return true;
		return false;
	}
};

class Zoologico {
private:
	vector<Habitat> habitats;
	int diasSimulacionRestantes;
	long long totalInvertidoComida;
	long long totalIngresosGenerados;
	vector<unique_ptr<Animal>> criasNacidas;

	random_device rd;
	mt19937 gen;

public:
	Zoologico() : diasSimulacionRestantes(0), totalInvertidoComida(0), totalIngresosGenerados(0), gen(rd()) {}

	void configurarZoologico() {
		cout << "\n--- Configuracion Inicial del Zoologico ---" << endl;

		int numHabitats;
		cout << "Ingrese la cantidad de habitats a crear: ";
		cin >> numHabitats;
		crearHabitatsAleatorios(numHabitats);

		int numAnimales;
		cout << "Ingrese la cantidad de animales a crear: ";
		cin >> numAnimales;
		crearAnimalesAleatorios(numAnimales);

		cout << "Ingrese la cantidad de dias que durara la simulacion: ";
		cin >> diasSimulacionRestantes;
		cout << "Configuracion completada. ¡Comienza la simulacion!" << endl;
	}
private:
	void crearHabitatsAleatorios(int cantidad) {
		vector<string> tiposHabitat = { "Aviario", "Acuario", "Laguna", "Bosque" };
		uniform_int_distribution<> distribTipos(0, tiposHabitat.size() - 1);

		for (int i = 0; i < cantidad; ++i) {
			string tipoAleatorio = tiposHabitat[distribTipos(gen)];
			habitats.emplace_back("H" + to_string(i + 1), tipoAleatorio);
			cout << "  - Habitat " << habitats.back().idUnico << " de tipo " << habitats.back().tipo << " creado." << endl;
		}
	}

	void crearAnimalesAleatorios(int cantidad) {
		vector<string> tiposAnimal = { "Ave", "Mamífero", "Reptil", "Pez", "Anfibio" };
		uniform_int_distribution<> distribTipos(0, tiposAnimal.size() - 1);
		int animalCount = 0;

		while (animalCount < cantidad) {
			string tipoAleatorio = tiposAnimal[distribTipos(gen)];
			string idAnimal = tipoAleatorio.substr(0, 1) + to_string(animalCount + 1);

			bool asignado = false;
			vector<int> habitatIndices(habitats.size());
			for (size_t i = 0; i < habitats.size(); ++i) habitatIndices[i] = i;
			shuffle(habitatIndices.begin(), habitatIndices.end(), gen);

			for (int index : habitatIndices) {
				if (habitats[index].esAnimalPermitido(tipoAleatorio)) {
					unique_ptr<Animal> nuevoAnimal;
					if (tipoAleatorio == "Ave") nuevoAnimal = make_unique<Ave>(idAnimal);
					else if (tipoAleatorio == "Mamífero") nuevoAnimal = make_unique<Mamifero>(idAnimal);
					else if (tipoAleatorio == "Reptil") nuevoAnimal = make_unique<Reptil>(idAnimal);
					else if (tipoAleatorio == "Pez") nuevoAnimal = make_unique<Pez>(idAnimal);
					else if (tipoAleatorio == "Anfibio") nuevoAnimal = make_unique<Anfibio>(idAnimal);

					if (nuevoAnimal) {
						habitats[index].animalesAsignados.push_back(std::move(nuevoAnimal));
						cout << "  - " << tipoAleatorio << " " << idAnimal << " creado y asignado a " << habitats[index].idUnico << "." << endl;
						asignado = true;
						animalCount++;
						break;
					}
				}
			}
			if (!asignado) {
				cout << "  - No se encontro habitat valido para " << tipoAleatorio << " " << idAnimal << ". Reintentando creacion..." << endl;
			}
		}
	}
public:
	void iniciarSimulacion() {
		const int totalDiasSimulacionInicial = diasSimulacionRestantes;

		while (diasSimulacionRestantes > 0) {
			std::cout << "\n--- Dia " << (totalDiasSimulacionInicial - diasSimulacionRestantes + 1) << " de Simulacion ---" << std::endl;
			mostrarMenuSimulacion();
			int opcion;
			std::cin >> opcion;

			switch (opcion) {
			case 1:
				verReporteAnimales();
				break;
			case 2:
				alimentarAnimales();
				break;
			case 3:
				avanzarDia();
				diasSimulacionRestantes--;
				break;
			case 4:
				reproduccionYNacimientos();
				break;
			case 5:
				sistemaEventosEspeciales();
				break;
			case 0:
				std::cout << "Saliendo de la simulacion." << std::endl;
				diasSimulacionRestantes = 0;
				break;
			default:
				std::cout << "Opcion no valida. Intente de nuevo." << std::endl;
				break;
			}
		}
		mostrarReporteFinal();
	}
private:
	void mostrarMenuSimulacion() const {
		cout << "\nMenu de Opciones:" << endl;
		cout << "1. Ver reporte de animales" << endl;
		cout << "2. Alimentar animales" << endl;
		cout << "3. Avanzar de dia" << endl;
		cout << "4. Reproduccion y nacimientos" << endl;
		cout << "5. Sistema de eventos especiales y emergencias" << endl;
		cout << "0. Salir de la simulacion" << endl;
		cout << "Seleccione una opcion: ";
	}

	void verReporteAnimales() const {
		std::cout << "\n--- Reporte de Animales ---" << std::endl;
		if (habitats.empty()) {
			std::cout << "No hay habitats creados." << std::endl;
			return;
		}

		for (const auto& habitat : habitats) {
			cout << "\nHabitat: " << habitat.idUnico << " (Tipo: " << habitat.tipo << ")" << endl;
			if (habitat.animalesAsignados.empty()) {
				cout << "  No hay animales en este habitat." << endl;
				continue;
			}
			for (const auto& animal : habitat.animalesAsignados) {
				cout << "  ID: " << animal->getIdUnico()
					<< ", Tipo: " << animal->getTipoAnimal()
					<< ", Descripcion: " << animal->mostrarDescripcion()
					<< ", Vida: " << (animal->estaVivo() ? "Vivo" : "Fallecido")
					<< ", Nutricion: " << (animal->estaDesnutrido() ? "Desnutrido" : "Nutrido")
					<< ", Salud: " << (animal->estaEnfermo() ? "Enfermo" : "Saludable")
					<< ", Comida Requerida: " << animal->getUnidadesComidaRequeridas() << endl;
			}
		}
	}
	void alimentarAnimales() {
		cout << "\n--- Alimentar Animales ---" << endl;
		int unidadesComidaConsumidas = 0;
		int costoTotalComida = 0;
		const int COSTO_UNIDAD_COMIDA = 50;
		for (auto& habitat : habitats) {
			for (auto& animal : habitat.animalesAsignados) {
				if (animal->estaVivo()) {
					int comidaNecesaria = animal->getUnidadesComidaRequeridas();
					animal->alimentar(comidaNecesaria);
					unidadesComidaConsumidas += comidaNecesaria;
					costoTotalComida += comidaNecesaria * COSTO_UNIDAD_COMIDA;
				}
			}
		}
		totalInvertidoComida += costoTotalComida;
		cout << "Unidades totales de comida consumidas: " << unidadesComidaConsumidas << endl;
		cout << "Costo total de la comida: " << costoTotalComida << " unidades." << endl;
	}
	void avanzarDia() {
		cout << "\n--- Avanzando al Siguiente Dia ---" << endl;
		long long ingresoDiario = 0;
		for (const auto& habitat : habitats) {
			for (const auto& animal : habitat.animalesAsignados) {
				if (animal->estaVivo()) {
					ingresoDiario += animal->getPrecio();
				}
			}
		}
		ingresoDiario = static_cast<long long>(0.5 * ingresoDiario);
		totalIngresosGenerados += ingresoDiario;
		cout << "Ingreso diario esperado generado: " << ingresoDiario << " unidades." << endl;
	}
	void reproduccionYNacimientos() {
		cout << "\n--- Reproducción y Nacimientos ---" << endl;
		cout << "Funcionalidad de reproduccion no implementada completamente en este ejemplo." << std::endl;
		cout << "Se creara una cria de ejemplo para demostrar el seguimiento." << endl;

		if (!habitats.empty()) {
			string idCria = "C" + std::to_string(criasNacidas.size() + 1);
			unique_ptr<Animal> nuevaCria = std::make_unique<Mamifero>(idCria);
			nuevaCria->setDesnutrido(false);
			nuevaCria->setEnfermo(false);
			bool asignado = false;
			for (auto& habitat : habitats) {
				if (habitat.esAnimalPermitido("Mamifero")) {
					habitat.animalesAsignados.push_back(std::move(nuevaCria));
					criasNacidas.push_back(std::move(habitat.animalesAsignados.back()));
					cout << "  - ¡Nacio una cria! " << idCria << " (Mamifero) en " << habitat.idUnico << "." << endl;
					asignado = true;
					break;
				}
			}
			if (!asignado) {
				cout << "  - No se pudo asignar la cria a un habitat valido." << endl;
			}
		}
		else {
			cout << "  - No hay habitats para que nazcan crias." << endl;
		}
	}
	void sistemaEventosEspeciales() {
		cout << "\n--- Sistema de Eventos Especiales y Emergencias ---" << endl;
		uniform_int_distribution<> distribEvento(0, 100);
		int probabilidad = distribEvento(gen);
		if (probabilidad < 20) {
			std::uniform_int_distribution<> tipoEvento(0, 4);
			int evento = tipoEvento(gen);

			switch (evento) {
			case 0:
				cout << "¡Alerta! Se ha detectado una enfermedad contagiosa en una especie." << endl;
				break;
			case 1:
				cout << "¡Alerta! Un animal se ha fugado de su habitat." << endl;
				break;
			case 2:
				cout << "¡Alerta! Un habitat ha sufrido daños." << endl;
				break;
			case 3:
				cout << "¡Noticia! Ha llegado un nuevo animal rescatado al zoologico." << endl;
				break;
			case 4:
				cout << "¡Triste noticia! Un animal ha fallecido por causas naturales." << endl;
				break;
			}
			cout << "El administrador debera tomar decisiones rapidas para mitigar el evento." << endl;
		}
		else {
			cout << "No ha ocurrido ningun evento especial este dia." << endl;
		}
	}
public:
	void mostrarReporteFinal() const {
		cout << "\n--- Reporte Final de la Simulacion ---" << endl;
		cout << "\n1. Detalle de todos los animales:" << endl;
		verReporteAnimales();
		long long sumatoriaPreciosVivos = 0;
		for (const auto& habitat : habitats) {
			for (const auto& animal : habitat.animalesAsignados) {
				if (animal->estaVivo()) {
					sumatoriaPreciosVivos += animal->getPrecio();
				}
			}
		}
		cout << "\n2. Sumatoria del precio de todos los animales vivos: " << sumatoriaPreciosVivos << " monedas." << endl;
		cout << "3. Total invertido en comida: " << totalInvertidoComida << " unidades." << endl;
		cout << "4. Total de ingresos generados esperados: " << totalIngresosGenerados << " unidades." << endl;
		cout << "\n5. Crias nacidas durante la simulacion:" << endl;

		if (criasNacidas.empty()) {
			cout << "  No nacieron crias durante la simulacion." << endl;
		}
		else {
			for (const auto& cria : criasNacidas) {
				cout << "  - ID: " << cria->getIdUnico()
					<< ", Tipo: " << cria->getTipoAnimal()
					<< ", Estado: " << (cria->estaVivo() ? "Vivo" : "Fallecido")
					<< ", Nutrición: " << (cria->estaDesnutrido() ? "Desnutrido" : "Nutrido")
					<< ", Salud: " << (cria->estaEnfermo() ? "Enfermo" : "Saludable") << endl;
			}
		}
	}
};