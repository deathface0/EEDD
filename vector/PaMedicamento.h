#pragma once

#include <string>
#include <iostream>

class PaMedicamento
{
private:
    int id_num;
    std::string id_alpha;
    std::string nombre;

public:
    PaMedicamento();
    
    PaMedicamento(int id_num, const std::string& id_alpha, const std::string& nombre);

    int getIdNum() const;
    std::string getIdAlpha() const;
    std::string getNombre() const;

    void setIdNum(int id);
    void setIdAlpha(const std::string& id);
    void setNombre(const std::string& nom);

    bool operator<(const PaMedicamento& other) const;

    friend std::ostream& operator<<(std::ostream& os, const PaMedicamento& med);
};