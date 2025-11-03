#pragma once

#include <string>
#include "PaMedicamento.h"
#include "VDinamico.h"

class MediExpress;

class Farmacia
{
private:
	std::string cif;
	std::string provincia;
	std::string localidad;
	std::string nombre;
	std::string direccion;
	std::string codPostal;

	VDinamico<PaMedicamento*> dispense;
	MediExpress* linkMedi;

public:
	Farmacia()
		: cif(""), provincia(""), localidad(""), nombre(""),
		direccion(""), codPostal(""), linkMedi(nullptr) {
	}

	Farmacia(const std::string& cif, const std::string& provincia,
		const std::string& localidad, const std::string& nombre,
		const std::string& direccion, const std::string& codPostal)
		: cif(cif), provincia(provincia), localidad(localidad),
		nombre(nombre), direccion(direccion), codPostal(codPostal),
		linkMedi(nullptr) {
	}

	// Getters
	std::string getCif() const { return cif; }
	std::string getProvincia() const { return provincia; }
	std::string getLocalidad() const { return localidad; }
	std::string getNombre() const { return nombre; }
	std::string getDireccion() const { return direccion; }
	std::string getCodPostal() const { return codPostal; }
	VDinamico<PaMedicamento*>& getDispense() { return dispense; }
	MediExpress* getLinkMedi() const { return linkMedi; }

	// Setters
	void setCif(const std::string& c) { cif = c; }
	void setProvincia(const std::string& p) { provincia = p; }
	void setLocalidad(const std::string& l) { localidad = l; }
	void setNombre(const std::string& n) { nombre = n; }
	void setDireccion(const std::string& d) { direccion = d; }
	void setCodPostal(const std::string& cp) { codPostal = cp; }
	void setLinkMedi(MediExpress* me) { linkMedi = me; }

	// Operadores
	bool operator<(const Farmacia& other) const { return cif < other.cif; }
	bool operator>(const Farmacia& other) const { return cif > other.cif; }
	bool operator==(const Farmacia& other) const { return cif == other.cif; }
	friend std::ostream& operator<<(std::ostream& os, const Farmacia& farmacia) {
		os << "Farmacia[CIF: " << farmacia.cif
			<< ", Nombre: " << farmacia.nombre
			<< ", Direccion: " << farmacia.direccion
			<< ", CP: " << farmacia.codPostal
			<< ", Localidad: " << farmacia.localidad
			<< ", Provincia: " << farmacia.provincia
			<< ", Medicamentos: " << farmacia.dispense.tamlog() << "]";
		return os;
	}

	void dispensarMedicam(PaMedicamento* med) { dispense.insert(med); }
	PaMedicamento* buscaMedicam(int id_num);
	void pedidoMedicam(int id_num);
};