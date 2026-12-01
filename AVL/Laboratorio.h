#pragma once

#include <string>
#include <iostream>

class Laboratorio
{
private:
    int id;
    std::string nombreLab;
    std::string direccion;
    std::string codPostal;
    std::string localidad;

public:
    Laboratorio() = default;

    Laboratorio(int id, const std::string& nombreLab, const std::string& direccion,
        const std::string& codPostal, const std::string& localidad)
        :id(id), nombreLab(nombreLab), direccion(direccion), codPostal(codPostal), localidad(localidad) { }

    int getId() const { return this->id; };
    std::string getNombreLab() const { return this->nombreLab; };
    std::string getDireccion() const { return this->direccion; };
    std::string getCodPostal() const { return this->codPostal; };
    std::string getLocalidad() const { return this->localidad; };

    void setId(int id) { this->id = id; };
    void setNombreLab(const std::string& nombre) { this->nombreLab = nombre; };
    void setDireccion(const std::string& dir) { this->direccion = dir; };
    void setCodPostal(const std::string& cp) { this->codPostal = cp; };
    void setLocalidad(const std::string& loc) { this->localidad = loc; };

    friend std::ostream& operator<<(std::ostream& os, const Laboratorio& lab) {
        os  << "Laboratorio[ID: " << lab.id
            << ", Nombre: " << lab.nombreLab
            << ", Dirección: " << lab.direccion
            << ", CP: " << lab.codPostal
            << ", Localidad: " << lab.localidad << "]";
        return os;
    }
};