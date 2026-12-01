#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <cctype>
#include "VDinamico.h"
#include "PaMedicamento.h"

int main(int argc, const char* argv[]) {
    VDinamico<PaMedicamento> vMedicamentos;

    std::ifstream is;
    std::stringstream columnas;
    std::string fila;
    int contador = 0;

    std::string id_number_str = "";
    std::string id_alpha = "";
    std::string nombre = "";

    is.open("../data/pa_medicamentos.csv");
    
    if (!is.good()) {
        std::cout << "Error de apertura en archivo" << std::endl;
        return 1;
    }

    std::cout << "=== CARGANDO MEDICAMENTOS ===" << std::endl;
    clock_t t_ini = clock();

    while (getline(is, fila)) {
        if (fila != "") {
            columnas.str(fila);
            columnas.clear();

            getline(columnas, id_number_str, ';');
            getline(columnas, id_alpha, ';');
            getline(columnas, nombre, ';');

            try {
                int id_num = std::stoi(id_number_str);
                PaMedicamento med(id_num, id_alpha, nombre);
                vMedicamentos.insert(med);
                contador++;
            } catch (const std::exception& e) {
                std::cerr << "Error procesando línea: " << fila << std::endl;
            }

            fila = "";
        }
    }

    is.close();

    std::cout << "Total medicamentos cargados: " << contador << std::endl;
    std::cout << "Tiempo de lectura: " << ((clock() - t_ini) / (float)CLOCKS_PER_SEC) << " segs." << std::endl;
    std::cout << std::endl;

    // Mostrar los primeros 50 medicamentos sin ordenar
    std::cout << "=== PRIMEROS 50 MEDICAMENTOS (SIN ORDENAR) ===" << std::endl;
    for (uint32_t i = 0; i < 50 && i < vMedicamentos.tamlog(); i++) {
        std::cout << i + 1 << ". " << vMedicamentos[i] << std::endl;
    }
    std::cout << std::endl;

    // Ordenar el vector usando std::sort (ya implementado en VDinamico::ordenar())
    std::cout << "=== ORDENANDO VECTOR POR ID_NUM ===" << std::endl;
    clock_t t_ord = clock();
    vMedicamentos.ordenar();
    std::cout << "Tiempo de ordenación: " << ((clock() - t_ord) / (float)CLOCKS_PER_SEC) << " segs." << std::endl;
    std::cout << std::endl;

    // Mostrar los primeros 50 medicamentos ordenados
    std::cout << "=== PRIMEROS 50 MEDICAMENTOS (ORDENADOS POR ID_NUM) ===" << std::endl;
    for (uint32_t i = 0; i < 50 && i < vMedicamentos.tamlog(); i++) {
        std::cout << i + 1 << ". " << vMedicamentos[i] << std::endl;
    }
    std::cout << std::endl;

    // Búsqueda binaria de medicamentos específicos usando std::lower_bound
    std::cout << "=== BÚSQUEDA BINARIA O(log n) usando std::lower_bound ===" << std::endl;
    int ids_buscar[] = {350, 409, 820, 9009, 12370};
    
    for (int id : ids_buscar) {
        // Crear un medicamento temporal para la búsqueda
        PaMedicamento temp(id, "", "");
        
        // std::lower_bound encuentra el primer elemento no menor que temp
        const PaMedicamento* inicio = &vMedicamentos[0];
        const PaMedicamento* fin = inicio + vMedicamentos.tamlog();
        const PaMedicamento* resultado = std::lower_bound(inicio, fin, temp);
        
        // Verificar si encontramos exactamente el ID buscado
        if (resultado != fin && resultado->getIdNum() == id) {
            int pos = resultado - inicio;
            std::cout << "ID " << id << " encontrado en posición " << pos << ": " 
                      << *resultado << std::endl;
        } else {
            std::cout << "ID " << id << " NO encontrado en el vector" << std::endl;
        }
    }
    std::cout << std::endl;

    // Búsqueda de medicamentos con "aceite"
    std::cout << "=== MEDICAMENTOS CON 'ACEITE' ===" << std::endl;
    std::string compuesto = "aceite";
    VDinamico<PaMedicamento*> medicamentosAceite;
    
    // Buscar todos los medicamentos que contengan el compuesto
    for (uint32_t i = 0; i < vMedicamentos.tamlog(); i++) {
        std::string nombreMed = vMedicamentos[i].getNombre();
        std::transform(nombreMed.begin(), nombreMed.end(), nombreMed.begin(), ::tolower);
        
        if (nombreMed.find(compuesto) != std::string::npos) {
            medicamentosAceite.insert(&vMedicamentos[i]);
        }
    }
    
    std::cout << "Encontrados " << medicamentosAceite.tamlog() << " medicamentos con 'aceite':" << std::endl;
    for (uint32_t i = 0; i < medicamentosAceite.tamlog(); i++) {
        std::cout << i + 1 << ". " << *medicamentosAceite[i] 
                  << " (dirección: " << medicamentosAceite[i] << ")" << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== PROGRAMA FINALIZADO ===" << std::endl;
    
    return 0;
}