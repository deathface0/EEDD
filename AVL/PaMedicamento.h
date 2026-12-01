#pragma once

#include <string>
#include <iostream>
#include "Laboratorio.h"

class PaMedicamento
{
private:
    int id_num;
    std::string id_alpha;
    std::string nombre;
    Laboratorio* serve;

public:
    PaMedicamento()
        : id_num(0), id_alpha(""), nombre(""), serve(nullptr) { }

    PaMedicamento(int id_num, const std::string& id_alpha, const std::string& nombre)
        : id_num(id_num), id_alpha(id_alpha), nombre(nombre), serve(nullptr) { }

    int getIdNum() const { return this->id_num; }
    std::string getIdAlpha() const { return this->id_alpha; }
    std::string getNombre() const { return this->nombre; }
    Laboratorio* getLab() const { return this->serve; }

    void setIdNum(int id) { id_num = id; }
    void setIdAlpha(const std::string& id) { id_alpha = id; }
    void setNombre(const std::string& nom) { nombre = nom; }
    void servidoPor(Laboratorio* lab) { serve = lab; }

    bool operator<(const PaMedicamento& other) const {return id_num < other.id_num;}
    friend std::ostream& operator<<(std::ostream& os, const PaMedicamento& med)
    {
        os << "ID: " << med.id_num << " | " << med.id_alpha << " | " << med.nombre;
        return os;
    }
};