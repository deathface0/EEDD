// @author Jorge Tudela Guzmán jtg00027@red.ujaen.es

#include "MediExpress.h"
#include <iostream>
#include <set>

void mostrarLista(ListaEnlazada<int>& lista, const std::string& mensaje) {
    std::cout << mensaje << std::endl;
    std::cout << "Lista (" << lista.tam() << " elementos): ";

    if (lista.tam() == 0) {
        std::cout << "(vacia)" << std::endl;
    }
    else {
        for (Iterador<int> it = lista.iterador(); !it.fin(); it.siguiente()) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

#define PRUEBA1
#define PRUEBA2

int main() {
#ifdef PRUEBA1
    std::cout << "=== PROGRAMA DE PRUEBA I - LISTA ENLAZADA ===" << std::endl << std::endl;

    std::cout << "=============================================" << std::endl;
    std::cout << "1. CREACION DE LISTA VACIA" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    ListaEnlazada<int> lista;
    mostrarLista(lista, "Lista inicialmente vacia:");

    std::cout << "=============================================" << std::endl;
    std::cout << "2. INSERCION DE VALORES DEL 101 AL 200 AL FINAL" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    for (int i = 101; i <= 200; i++) {
        lista.insertaFin(i);
    }
    mostrarLista(lista, "Lista despues de insertar 101-200:");

    std::cout << "=============================================" << std::endl;
    std::cout << "3. INSERCION DE VALORES DEL 98 AL 1 AL INICIO" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    for (int i = 98; i >= 1; i--) {
        lista.insertaInicio(i);
    }
    mostrarLista(lista, "Lista despues de insertar 98-1 al inicio:");

    std::cout << "=============================================" << std::endl;
    std::cout << "4. INSERCION DEL VALOR 100 DELANTE DE 101" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    for (Iterador<int> it = lista.iterador(); !it.fin(); it.siguiente()) {
        if (*it == 101) {
            int valor = 100;
            lista.insertaDelante(it, valor);
            break;
        }
    }
    mostrarLista(lista, "Lista despues de insertar 100 delante de 101:");

    std::cout << "=============================================" << std::endl;
    std::cout << "5. INSERCION DEL VALOR 99 DETRAS DE 98" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    for (Iterador<int> it = lista.iterador(); !it.fin(); it.siguiente()) {
        if (*it == 98) {
            int valor = 99;
            lista.insertaDetras(it, valor);
            break;
        }
    }
    mostrarLista(lista, "Lista despues de insertar 99 detras de 98:");

    std::cout << "=============================================" << std::endl;
    std::cout << "6. BORRADO DE LOS 10 PRIMEROS Y 10 ULTIMOS ELEMENTOS" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    std::cout << "Eliminando los 10 primeros elementos..." << std::endl;
    for (int i = 0; i < 10; i++) {
        lista.borraInicio();
    }

    std::cout << "Eliminando los 10 ultimos elementos..." << std::endl;
    for (int i = 0; i < 10; i++) {
        lista.borraFinal();
    }

    mostrarLista(lista, "Lista despues de borrar 10 primeros y 10 ultimos:");

    std::cout << "=============================================" << std::endl;
    std::cout << "7. BORRADO DE TODOS LOS MULTIPLOS DE 10" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    Iterador<int> it = lista.iterador();
    while (!it.fin()) {
        if (*it % 10 == 0) {
            Iterador<int> temp = it;
            it.siguiente();
            lista.borrar(temp);
        }
        else {
            it.siguiente();
        }
    }

    mostrarLista(lista, "Lista despues de borrar multiplos de 10:");

    std::cout << "=============================================" << std::endl;
    std::cout << "FIN DE LA PRUEBA I" << std::endl;
    std::cout << "=============================================" << std::endl;
#endif
#ifdef PRUEBA2
    std::cout << "=== PROGRAMA DE PRUEBA II - MediExpress ===" << std::endl << std::endl;

    // Cargar datos desde los ficheros
    MediExpress mediExpress("pa_medicamentos.csv", "laboratorios.csv");

    // 1. Buscar y mostrar todos los laboratorios ubicados en Granada o provincia
    std::cout << "\n=============================================" << std::endl;
    std::cout << "1. LABORATORIOS EN GRANADA:" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    ListaEnlazada<Laboratorio*> labsGranada = mediExpress.buscarLabCiudad("Granada");
    Iterador<Laboratorio*> itGranada = labsGranada.iterador();
    while (!itGranada.fin()) {
        std::cout << *itGranada.dato() << std::endl;
        itGranada.siguiente();
    }
    std::cout << "Total: " << labsGranada.tam() << " laboratorios en Granada" << std::endl;

    // 2. Indicar cuantos laboratorios hay en Jaen
    std::cout << "\n=============================================" << std::endl;
    std::cout << "2. LABORATORIOS EN JAEN:" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    ListaEnlazada<Laboratorio*> labsJaen = mediExpress.buscarLabCiudad("Jaen");
    std::cout << "Total: " << labsJaen.tam() << " laboratorios en Jaen" << std::endl;

    // 3. Indicar cuantos laboratorios hay en Madrid y mostrar los 10 primeros
    std::cout << "\n=============================================" << std::endl;
    std::cout << "3. LABORATORIOS EN MADRID:" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    ListaEnlazada<Laboratorio*> labsMadrid = mediExpress.buscarLabCiudad("Madrid");
    std::cout << "Total: " << labsMadrid.tam() << " laboratorios en Madrid" << std::endl;
    std::cout << "\nPrimeros 10 laboratorios:" << std::endl;

    Iterador<Laboratorio*> itMadrid = labsMadrid.iterador();
    itMadrid = labsMadrid.iterador();
    for (int i = 0; !itMadrid.fin() && i < 10; itMadrid.siguiente(), i++) {
        std::cout << (i + 1) << ". " << *itMadrid.dato() << std::endl;
    }

    // 4. Indicar y mostrar laboratorios que suministran productos "ACEITES"
    std::cout << "\n=============================================" << std::endl;
    std::cout << "4. LABORATORIOS QUE SUMINISTRAN ACEITES:" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;

    std::string buscarAceites = "ACEITE";
    VDinamico<PaMedicamento*> medicamentosAceites = mediExpress.buscarCompuesto(buscarAceites);
    std::cout << "Medicamentos encontrados con 'ACEITE': " << medicamentosAceites.tamlog() << std::endl;

    // Usar un set para evitar laboratorios repetidos
    std::set<Laboratorio*> labsUnicos;
    for (uint32_t i = 0; i < medicamentosAceites.tamlog(); i++) {
        Laboratorio* lab = medicamentosAceites[i]->getLab();
        if (lab != nullptr) {
            labsUnicos.insert(lab);
        }
    }

    std::cout << "\nLaboratorios que suministran aceites:" << std::endl;
    int contAceites = 0;
    for (auto lab : labsUnicos) {
        std::cout << (contAceites++) << ". " << *lab << std::endl;
    }
    std::cout << "Total: " << labsUnicos.size() << " laboratorios" << std::endl;

    // 5. Asignar los medicamentos sin suministrador a laboratorios de Madrid
    std::cout << "\n=============================================" << std::endl;
    std::cout << "5. ASIGNACION DE MEDICAMENTOS SIN LABORATORIO:" << std::endl;
    std::cout << "---------------------------------------------" << std::endl;
    VDinamico<PaMedicamento*> medicamentosSinLab = mediExpress.getMedicamSinLab();
    std::cout << "Medicamentos sin laboratorio: " << medicamentosSinLab.tamlog() << std::endl;

    if (medicamentosSinLab.tamlog() > 0) {
        itMadrid = labsMadrid.iterador();
        uint32_t medIndex = 0;
        int labIndex = 0;

        while (!itMadrid.fin() && medIndex < medicamentosSinLab.tamlog()) {
            mediExpress.suministrarMed(medicamentosSinLab[medIndex], itMadrid.dato());
            medIndex++;
            labIndex++;
            itMadrid.siguiente();
        }

        std::cout << "Asignados " << medIndex << " medicamentos a "
            << labIndex << " laboratorios de Madrid" << std::endl;

        // Verificar que ya no hay medicamentos sin laboratorio
        VDinamico<PaMedicamento*> medicamentosSinLabDespues = mediExpress.getMedicamSinLab();
        std::cout << "Medicamentos sin laboratorio despues de la asignacion: "
            << medicamentosSinLabDespues.tamlog() << std::endl;

        // Mostrar algunos ejemplos de la asignacion
        std::cout << "\nEjemplos de asignaciones realizadas:" << std::endl;
        for (uint32_t i = 0; i < std::min((uint32_t)5, medicamentosSinLab.tamlog()); i++) {
            std::cout << "  - " << *medicamentosSinLab[i]
                << "\n    --> " << *medicamentosSinLab[i]->getLab() << std::endl;
        }
    }
#endif

    return 0;
}
