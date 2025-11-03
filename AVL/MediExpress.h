#pragma once

#include "VDinamico.h"
#include "ListaEnlazada.h"
#include "PaMedicamento.h"
#include "Laboratorio.h"
#include "AVL.h"
#include <string>

class Farmacia;

class MediExpress
{
private:
    VDinamico<PaMedicamento*> medication;
    ListaEnlazada<Laboratorio*> labs;
    AVL<Farmacia*> pharmacy;

public:
    MediExpress();
    MediExpress(const std::string& ficheroMedicamentos, const std::string& ficheroLaboratorios, const std::string& ficheroFarmacias);
    ~MediExpress();

    void agregarMedicamento(PaMedicamento* med);
    void agregarLaboratorio(Laboratorio* lab);
    void agregarFarmacia(Farmacia* f);

    void suministrarMed(PaMedicamento* pa, Laboratorio* l);
    Laboratorio* buscarLab(const std::string& nombreLab);
    ListaEnlazada<Laboratorio*> buscarLabCiudad(const std::string& nombreCiudad);

    PaMedicamento* buscarCompuesto(int id_num);

    VDinamico<PaMedicamento*> getMedicamSinLab();

    void suministrarFarmacia(Farmacia* f, int id_num);
    Farmacia* buscarFarmacia(const std::string& cif);
    ListaEnlazada<Laboratorio*> buscarLabs(const std::string& nombrePA);

    VDinamico<PaMedicamento*>& getMedicamentos() { return this->medication; }
    ListaEnlazada<Laboratorio*>& getLaboratorios() { return this->labs; }
    AVL<Farmacia*>& getFarmacias() { return this->pharmacy; }
};