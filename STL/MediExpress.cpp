#include "MediExpress.h"
#include "Farmacia.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

MediExpress::MediExpress()
{
}

MediExpress::MediExpress(const std::string& ficheroMedicamentos,
    const std::string& ficheroLaboratorios,
    const std::string& ficheroFarmacias)
{
    // 1. Leer pa_medicamentos.csv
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
            medication[idNum] = med;
        }
    }
    fileMed.close();

    // 2. Leer laboratorios.csv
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
            labs.push_back(lab);
        }
    }
    fileLab.close();

    // 3. Leer farmacias.csv
    std::ifstream fileFarm(ficheroFarmacias);
    if (!fileFarm.is_open()) {
        std::cerr << "Error al abrir el fichero: " << ficheroFarmacias << std::endl;
        return;
    }

    std::vector<std::string> cifsFarmacias;

    while (std::getline(fileFarm, linea)) {
        std::stringstream ss(linea);
        std::string cif, provincia, localidad, nombre, direccion, codPostal;

        if (std::getline(ss, cif, ';') &&
            std::getline(ss, provincia, ';') &&
            std::getline(ss, localidad, ';') &&
            std::getline(ss, nombre, ';') &&
            std::getline(ss, direccion, ';') &&
            std::getline(ss, codPostal, ';')) {

            Farmacia* farm = new Farmacia(cif, provincia, localidad, nombre, direccion, codPostal);
            agregarFarmacia(farm);
            cifsFarmacias.push_back(cif);
        }
    }
    fileFarm.close();

    // 4. Enlazar medicamentos con laboratorios (cada 2 medicamentos con 1 laboratorio)
    auto itLab = labs.begin();
    size_t medCount = 0;

    for (auto& pair : medication) {
        if (itLab != labs.end()) {
            pair.second->servidoPor(*itLab);
            medCount++;

            // Cada 2 medicamentos cambiamos de laboratorio
            if (medCount % 2 == 0) {
                ++itLab;
            }
        }
    }

    // 5. Enlazar farmacias con medicamentos (100 medicamentos por farmacia con stock de 10)
    std::vector<int> medicationIds;
    for (const auto& pair : medication) {
        medicationIds.push_back(pair.first);
    }

    for (size_t i = 0; i < cifsFarmacias.size(); i++) {
        Farmacia* farmacia = buscarFarmacia(cifsFarmacias[i]);

        if (farmacia == nullptr)
            continue;

        for (int j = 0; j < 100; j++) {
            size_t medIdx = (i * 100 + j) % medicationIds.size();
            int idNum = medicationIds[medIdx];
            suministrarFarmacia(farmacia, idNum, 10);
        }
    }

    std::cout << "Carga completada:" << std::endl;
    std::cout << "- Medicamentos cargados: " << medication.size() << std::endl;
    std::cout << "- Laboratorios cargados: " << labs.size() << std::endl;
    std::cout << "- Farmacias cargadas: " << pharmacy.size() << std::endl;
}

MediExpress::~MediExpress()
{
    // Liberar memoria de los medicamentos
    for (auto& pair : medication) {
        delete pair.second;
    }

    // Liberar memoria de los laboratorios
    for (auto lab : labs) {
        delete lab;
    }

    // Liberar memoria de las farmacias
    for (auto farm : pharmacy) {
        delete farm;
    }
}

void MediExpress::agregarMedicamento(PaMedicamento* med)
{
    if (med != nullptr) {
        medication[med->getIdNum()] = med;
    }
}

void MediExpress::agregarLaboratorio(Laboratorio* lab)
{
    if (lab != nullptr) {
        labs.push_back(lab);
    }
}

void MediExpress::agregarFarmacia(Farmacia* f)
{
    if (f != nullptr) {
        f->setLinkMedi(this);
        pharmacy.push_back(f);
    }
}

void MediExpress::suministrarMed(PaMedicamento* pa, Laboratorio* l)
{
    if (pa != nullptr) {
        pa->servidoPor(l);
    }
}

Laboratorio* MediExpress::buscarLab(const std::string& nombreLab)
{
    for (auto lab : labs) {
        if (lab->getNombreLab().find(nombreLab) != std::string::npos) {
            return lab;
        }
    }
    return nullptr;
}

std::vector<Laboratorio*> MediExpress::buscarLabCiudad(const std::string& nombreCiudad)
{
    std::vector<Laboratorio*> encontrados;

    for (auto lab : labs) {
        if (lab->getLocalidad().find(nombreCiudad) != std::string::npos) {
            encontrados.push_back(lab);
        }
    }

    return encontrados;
}

PaMedicamento* MediExpress::buscarCompuesto(int id_num)
{
    auto it = medication.find(id_num);
    if (it != medication.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<PaMedicamento*> MediExpress::getMedicamSinLab()
{
    std::vector<PaMedicamento*> encontrados;

    for (const auto& pair : medication) {
        if (pair.second->getLab() == nullptr) {
            encontrados.push_back(pair.second);
        }
    }

    return encontrados;
}

void MediExpress::suministrarFarmacia(Farmacia* f, int id_num, int cantidad)
{
    if (f == nullptr) return;

    PaMedicamento* medicamento = buscarCompuesto(id_num);
    if (medicamento != nullptr) {
        f->nuevoStock(id_num, cantidad);
    }
}

Farmacia* MediExpress::buscarFarmacia(const std::string& cif)
{
    for (auto farm : pharmacy) {
        if (farm->getCif() == cif) {
            return farm;
        }
    }
    return nullptr;
}

std::vector<Laboratorio*> MediExpress::buscarLabs(const std::string& nombrePA)
{
    std::set<Laboratorio*> laboratoriosUnicos;

    for (const auto& pair : medication) {
        if (pair.second->getNombre().find(nombrePA) == std::string::npos)
            continue;

        Laboratorio* lab = pair.second->getLab();
        if (lab != nullptr) {
            laboratoriosUnicos.insert(lab);
        }
    }

    return std::vector<Laboratorio*>(laboratoriosUnicos.begin(), laboratoriosUnicos.end());
}

std::vector<Farmacia*> MediExpress::buscarFarmacias(const std::string& provincia)
{
    std::vector<Farmacia*> encontradas;

    for (auto farm : pharmacy) {
        if (farm->getProvincia() == provincia) {
            encontradas.push_back(farm);
        }
    }

    return encontradas;
}

bool MediExpress::eliminarMedicamento(int id_num)
{
    // Buscar si existe el medicamento
    auto it = medication.find(id_num);
    if (it == medication.end()) {
        return false;
    }

    // Eliminar el stock de todas las farmacias
    for (auto farm : pharmacy) {
        farm->eliminarStock(id_num);
    }

    // Eliminar el medicamento del map
    delete it->second;
    medication.erase(it);

    return true;
}