#pragma once

#include <string>
#include <map>
#include <vector>
#include <list>
#include "PaMedicamento.h"
#include "Laboratorio.h"

class Farmacia;

class MediExpress
{
private:
    std::map<int, PaMedicamento*> medication;
    std::list<Laboratorio*> labs;
    std::vector<Farmacia*> pharmacy;

public:
    MediExpress();
    MediExpress(const std::string& ficheroMedicamentos,
        const std::string& ficheroLaboratorios,
        const std::string& ficheroFarmacias);
    ~MediExpress();

    void agregarMedicamento(PaMedicamento* med);
    void agregarLaboratorio(Laboratorio* lab);
    void agregarFarmacia(Farmacia* f);

    void suministrarMed(PaMedicamento* pa, Laboratorio* l);
    Laboratorio* buscarLab(const std::string& nombreLab);
    std::vector<Laboratorio*> buscarLabCiudad(const std::string& nombreCiudad);

    PaMedicamento* buscarCompuesto(int id_num);

    std::vector<PaMedicamento*> getMedicamSinLab();

    void suministrarFarmacia(Farmacia* f, int id_num, int cantidad);
    Farmacia* buscarFarmacia(const std::string& cif);
    std::vector<Laboratorio*> buscarLabs(const std::string& nombrePA);
    std::vector<Farmacia*> buscarFarmacias(const std::string& provincia);
    bool eliminarMedicamento(int id_num);

    std::map<int, PaMedicamento*>& getMedicamentos() { return medication; }
    std::list<Laboratorio*>& getLaboratorios() { return labs; }
    std::vector<Farmacia*>& getFarmacias() { return pharmacy; }
};