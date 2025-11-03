#include "MediExpress.h"
#include "Farmacia.h"
#include <fstream>
#include <sstream>

MediExpress::MediExpress()
{
}

MediExpress::MediExpress(const std::string& ficheroMedicamentos, const std::string& ficheroLaboratorios, const std::string& ficheroFarmacias)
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
            this->medication.insert(med);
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
            this->labs.insertaFin(lab);
        }
    }
    fileLab.close();

    // 3. Leer farmacias.csv y almacenar en el AVL
    std::ifstream fileFarm(ficheroFarmacias);
    if (!fileFarm.is_open()) {
        std::cerr << "Error al abrir el fichero: " << ficheroFarmacias << std::endl;
        return;
    }

    VDinamico<std::string> cifsFarmacias;

    while (std::getline(fileFarm, linea)) {
        std::stringstream ss(linea);
        std::string cif, nombre, direccion, telefono, codPostal, localidad;

        if (std::getline(ss, cif, ';') &&
            std::getline(ss, nombre, ';') &&
            std::getline(ss, direccion, ';') &&
            std::getline(ss, telefono, ';') &&
            std::getline(ss, codPostal, ';') &&
            std::getline(ss, localidad, ';')) {

            Farmacia* farm = new Farmacia(cif, nombre, direccion, telefono, codPostal, localidad);
            this->agregarFarmacia(farm);
            cifsFarmacias.insert(cif);
        }
    }
    fileFarm.close();

    // 4. Enlazar medicamentos con laboratorios (cada 2 medicamentos con 1 laboratorio)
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

    // 5. Enlazar farmacias con medicamentos de forma cíclica (100 medicamentos por farmacia)
    uint32_t totalFarmacias = cifsFarmacias.tamlog();

    for (uint32_t i = 0; i < totalFarmacias; i++) {
        Farmacia* farmacia = buscarFarmacia(cifsFarmacias[i]);

        if (farmacia == nullptr)
            continue;

        for (int j = 0; j < 100; j++) {
            uint32_t medIdx = (i * 100 + j) % this->medication.tamlog();
            int idNum = this->medication[medIdx]->getIdNum();
            suministrarFarmacia(farmacia, idNum);
        }
    }

    std::cout << "Carga completada:" << std::endl;
    std::cout << "- Medicamentos cargados: " << this->medication.tamlog() << std::endl;
    std::cout << "- Laboratorios cargados: " << this->labs.tam() << std::endl;
    std::cout << "- Farmacias cargadas: " << totalFarmacias << std::endl;
    std::cout << "- Medicamentos enlazados con laboratorios: " << medIndex << std::endl;
    std::cout << "- Medicamentos sin laboratorio: " << (this->medication.tamlog() - medIndex) << std::endl;
}

MediExpress::~MediExpress()
{
    // Liberar memoria de los medicamentos
    for (uint32_t i = 0; i < medication.tamlog(); i++) {
        delete medication[i];
    }

    // Liberar memoria de los laboratorios
    Iterador<Laboratorio*> itLab = labs.iterador();
    while (!itLab.fin()) {
        delete itLab.dato();
        itLab.siguiente();
    }

    // Liberar memoria de las farmacias
    VDinamico<Farmacia**> farmacias = pharmacy.recorreInorden();
    for (uint32_t i = 0; i < farmacias.tamlog(); i++) {
        delete* farmacias[i];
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

void MediExpress::agregarFarmacia(Farmacia* f)
{
    if (f != nullptr) {
        f->setLinkMedi(this);
        this->pharmacy.inserta(f);
    }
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

PaMedicamento* MediExpress::buscarCompuesto(int id_num)
{
    for (uint32_t i = 0; i < this->medication.tamlog(); i++) {
        if (this->medication[i]->getIdNum() == id_num) {
            return this->medication[i];
        }
    }
    return nullptr;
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

void MediExpress::suministrarFarmacia(Farmacia* f, int id_num)
{
    if (f == nullptr) return;

    PaMedicamento* medicamento = buscarCompuesto(id_num);
    if (medicamento != nullptr)
        f->dispensarMedicam(medicamento);
}

Farmacia* MediExpress::buscarFarmacia(const std::string& cif)
{
    // Recorrer el AVL en inorden y buscar por CIF
    VDinamico<Farmacia**> farmacias = pharmacy.recorreInorden();

    for (uint32_t i = 0; i < farmacias.tamlog(); i++) {
        if ((*farmacias[i])->getCif() == cif) 
            return *farmacias[i];
    }

    return nullptr;
}

ListaEnlazada<Laboratorio*> MediExpress::buscarLabs(const std::string& nombrePA)
{
    ListaEnlazada<Laboratorio*> encontrados;

    // Buscar todos los medicamentos que coincidan con el nombre (búsqueda parcial)
    for (uint32_t i = 0; i < this->medication.tamlog(); i++) {
        if (this->medication[i]->getNombre().find(nombrePA) == std::string::npos)
            continue;

        Laboratorio* lab = this->medication[i]->getLab();

        if (lab == nullptr)
            continue;

        // Verificar que no esté ya en la lista
        bool yaExiste = false;
        Iterador<Laboratorio*> it = encontrados.iterador();
        while (!it.fin()) {
            if (it.dato()->getId() == lab->getId()) {
                yaExiste = true;
                break;
            }
            it.siguiente();
        }
        if (!yaExiste) {
            encontrados.insertaFin(lab);
        }
    }

    return encontrados;
}