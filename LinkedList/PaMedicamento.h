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
    PaMedicamento();
    
    PaMedicamento(int id_num, const std::string& id_alpha, const std::string& nombre);

    int getIdNum() const;
    std::string getIdAlpha() const;
    std::string getNombre() const;
    Laboratorio* getLab() const { return this->serve; }

    void setIdNum(int id);
    void setIdAlpha(const std::string& id);
    void setNombre(const std::string& nom);
    void servidoPor(Laboratorio* lab) { this->serve = lab; }

    bool operator<(const PaMedicamento& other) const;

    friend std::ostream& operator<<(std::ostream& os, const PaMedicamento& med);
};