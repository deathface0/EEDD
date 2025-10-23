#include "MediExpress.h"
#include <fstream>
#include <sstream>

MediExpress::MediExpress()
{
}

MediExpress::MediExpress(const std::string& ficheroMedicamentos, const std::string& ficheroLaboratorios)
{
    // Leer pa_medicamentos.csv
    std::ifstream fileMed(ficheroMedicamentos);
    if (!fileMed.is_open()) {
        std::cerr << "Error al abrir el fichero: " << ficheroMedicamentos << std::endl;
        return;
    }

    std::string linea;
    while (std::getline(fileMed, linea)) {
        std::stringstream ss(linea);
        std::string idNumStr, idAlpha, nombre;

        if (std::getline(ss, idNumStr, ';') &&
            std::getline(ss, idAlpha, ';') &&
            std::getline(ss, nombre, ';')) {

            int idNum = std::stoi(idNumStr);
            PaMedicamento* med = new PaMedicamento(idNum, idAlpha, nombre);
            this->medication.insert(med);
        }
    }
    fileMed.close();

    // Leer laboratorios.csv
    std::ifstream fileLab(ficheroLaboratorios);
    if (!fileLab.is_open()) {
        std::cerr << "Error al abrir el fichero: " << ficheroLaboratorios << std::endl;
        return;
    }

    while (std::getline(fileLab, linea)) {
        std::stringstream ss(linea);
        std::string idStr, nombreLab, direccion, codPostal, localidad;

        if (std::getline(ss, idStr, ';') &&
            std::getline(ss, nombreLab, ';') &&
            std::getline(ss, direccion, ';') &&
            std::getline(ss, codPostal, ';') &&
            std::getline(ss, localidad, ';')) {

            int id = std::stoi(idStr);
            Laboratorio* lab = new Laboratorio(id, nombreLab, direccion, codPostal, localidad);
            this->labs.insertaFin(lab);
        }
    }
    fileLab.close();

    // Enlazar medicamentos con laboratorios (cada 2 medicamentos con 1 laboratorio)
    Iterador<Laboratorio*> itLab = this->labs.iterador();
    uint32_t medIndex = 0;

    while (!itLab.fin() && medIndex < this->medication.tamlog()) {
        Laboratorio* labActual = itLab.dato();

        // Enlazar el primer medicamento
        if (medIndex < this->medication.tamlog()) {
            this->medication[medIndex]->servidoPor(labActual);
            medIndex++;
        }

        // Enlazar el segundo medicamento
        if (medIndex < this->medication.tamlog()) {
            this->medication[medIndex]->servidoPor(labActual);
            medIndex++;
        }

        itLab.siguiente();
    }

    std::cout << "Carga completada:" << std::endl;
    std::cout << "- Medicamentos cargados: " << this->medication.tamlog() << std::endl;
    std::cout << "- Laboratorios cargados: " << this->labs.tam() << std::endl;
    std::cout << "- Medicamentos enlazados: " << medIndex << std::endl;
    std::cout << "- Medicamentos sin laboratorio: " << (this->medication.tamlog() - medIndex) << std::endl;
}

MediExpress::~MediExpress()
{
    // Liberar memoria de los medicamentos
    for (uint32_t i = 0; i < medication.tamlog(); i++) {
        delete medication[i];
    }

    // Liberar memoria de los laboratorios
    Iterador<Laboratorio*> it = labs.iterador();
    while (!it.fin()) {
        delete it.dato();
        it.siguiente();
    }
}

void MediExpress::agregarMedicamento(PaMedicamento* med)
{
    this->medication.insert(med);
}

void MediExpress::agregarLaboratorio(Laboratorio* lab)
{
    this->labs.insertaFin(lab);
}

void MediExpress::suministrarMed(PaMedicamento* pa, Laboratorio* l)
{
    pa->servidoPor(l);
}

Laboratorio* MediExpress::buscarLab(const std::string& nombreLab)
{
    Iterador<Laboratorio*> it = this->labs.iterador();
    while (!it.fin()) {
        if (it.dato()->getNombreLab().find(nombreLab) != std::string::npos)
            return it.dato();

        it.siguiente();
    }

    return nullptr;
}

ListaEnlazada<Laboratorio*> MediExpress::buscarLabCiudad(const std::string& nombreCiudad)
{
    ListaEnlazada<Laboratorio*> encontrados;

    Iterador<Laboratorio*> it = this->labs.iterador();
    while (!it.fin()) {
        if (it.dato()->getLocalidad().find(nombreCiudad) != std::string::npos)
            encontrados.insertaFin(it.dato());

        it.siguiente();
    }

    return encontrados;
}

VDinamico<PaMedicamento*> MediExpress::buscarCompuesto(std::string& nombrePA)
{
    VDinamico<PaMedicamento*> encontrados;

    for (uint32_t i = 0; i < this->medication.tamlog(); i++) {
        if (this->medication[i]->getNombre().find(nombrePA) != std::string::npos)
            encontrados.insert(this->medication[i]);
    }

    return encontrados;
}

VDinamico<PaMedicamento*> MediExpress::getMedicamSinLab()
{
    VDinamico<PaMedicamento*> encontrados;

    for (uint32_t i = 0; i < this->medication.tamlog(); i++) {
        if (this->medication[i]->getLab() == nullptr)
            encontrados.insert(this->medication[i]);
    }

    return encontrados;
}