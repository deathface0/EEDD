#pragma once

#include "VDinamico.h"
#include "ListaEnlazada.h"
#include "PaMedicamento.h"
#include "Laboratorio.h"
#include <string>

class MediExpress
{
private:
    VDinamico<PaMedicamento*> medication;
    ListaEnlazada<Laboratorio*> labs;

public:
    MediExpress();
    MediExpress(const std::string& ficheroMedicamentos, const std::string& ficheroLaboratorios);
    ~MediExpress();

    void agregarMedicamento(PaMedicamento* med);
    void agregarLaboratorio(Laboratorio* lab);

    void suministrarMed(PaMedicamento* pa, Laboratorio* l);
    Laboratorio* buscarLab(const std::string& nombreLab);
    ListaEnlazada<Laboratorio*> buscarLabCiudad(const std::string& nombreCiudad);
    VDinamico<PaMedicamento*> buscarCompuesto(std::string& nombrePA);
    VDinamico<PaMedicamento*> getMedicamSinLab();

    VDinamico<PaMedicamento*>& getMedicamentos() { return this->medication; };
    ListaEnlazada<Laboratorio*>& getLaboratorios() { return this->labs; };
};