// @author Jorge Tudela Guzman jtg00027@red.ujaen.es

#include <iostream>
#include "MediExpress.h"
#include "Farmacia.h"
#include "PaMedicamento.h"

int main()
{
    MediExpress sistema("pa_medicamentos.csv", "laboratorios.csv", "farmacias.csv");

    std::cout << std::endl << "Sistema inicializado correctamente." << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // ============================================================================
    // 1: Compra de magnesio en Sevilla
    // ============================================================================
    std::cout << "1: Compra de magnesio en farmacias de Sevilla" << std::endl;
    std::cout << "-----------------------------------------------------" << std::endl;

    std::vector<Farmacia*> farmaciasSevilla = sistema.buscarFarmacias("SEVILLA");
    std::cout << "Farmacias en Sevilla: " << farmaciasSevilla.size() << std::endl << std::endl;

    const int OXIDO_MAGNESIO = 3640;
    const int CARBONATO_MAGNESIO = 3632;
    const int CLORURO_MAGNESIO = 3633;

    for (auto farmacia : farmaciasSevilla) {
        std::cout << "Farmacia: " << farmacia->getNombre() << " (CIF: " << farmacia->getCif() << ")" << std::endl;

        // 12 personas intentan comprar
        for (int persona = 1; persona <= 12; persona++) {
            PaMedicamento* medicamentoComprado = nullptr;
            int stockInicial = 0;
            bool compraExitosa = false;

            // Intentar comprar OXIDO DE MAGNESIO
            stockInicial = farmacia->comprarMedicam(OXIDO_MAGNESIO, 1, medicamentoComprado);
            if (medicamentoComprado != nullptr) {
                compraExitosa = true;
            }

            // Si no hay, intentar CARBONATO DE MAGNESIO
            if (!compraExitosa) {
                stockInicial = farmacia->comprarMedicam(CARBONATO_MAGNESIO, 1, medicamentoComprado);
                if (medicamentoComprado != nullptr) {
                    compraExitosa = true;
                }
            }

            // Si no hay, intentar CLORURO DE MAGNESIO
            if (!compraExitosa) {
                stockInicial = farmacia->comprarMedicam(CLORURO_MAGNESIO, 1, medicamentoComprado);
            }
        }

        // Mostrar stock actual de los medicamentos de magnesio
        std::cout << "  Stock actual:" << std::endl;

        PaMedicamento* oxido = sistema.buscarCompuesto(OXIDO_MAGNESIO);
        if (oxido) {
            int stock = farmacia->getStock(OXIDO_MAGNESIO);
            std::cout << "    - OXIDO DE MAGNESIO (ID=" << OXIDO_MAGNESIO << "): " << stock << " unidades" << std::endl;
        }

        PaMedicamento* carbonato = sistema.buscarCompuesto(CARBONATO_MAGNESIO);
        if (carbonato) {
            int stock = farmacia->getStock(CARBONATO_MAGNESIO);
            std::cout << "    - CARBONATO DE MAGNESIO (ID=" << CARBONATO_MAGNESIO << "): " << stock << " unidades" << std::endl;
        }

        PaMedicamento* cloruro = sistema.buscarCompuesto(CLORURO_MAGNESIO);
        if (cloruro) {
            int stock = farmacia->getStock(CLORURO_MAGNESIO);
            std::cout << "    - CLORURO DE MAGNESIO (ID=" << CLORURO_MAGNESIO << "): " << stock << " unidades" << std::endl;
        }

        std::cout << std::endl;
    }

    std::cout << "========================================" << std::endl << std::endl;

    // ============================================================================
    // 2: Localizar farmacias de Madrid con medicamentos con "VIRUS"
    // ============================================================================
    std::cout << "2: Farmacias de Madrid con medicamentos que contienen 'VIRUS'" << std::endl;
    std::cout << "--------------------------------------------------------------------" << std::endl;

    std::vector<Farmacia*> farmaciasMadrid = sistema.buscarFarmacias("Madrid");
    std::vector<Farmacia*> farmaciasConVirus;

    for (auto farmacia : farmaciasMadrid) {
        std::vector<PaMedicamento*> medicamentosVirus = farmacia->buscarMedicamNombre("VIRUS");

        if (!medicamentosVirus.empty()) {
            farmaciasConVirus.push_back(farmacia);
        }
    }

    std::cout << "Total de farmacias en Madrid con medicamentos 'VIRUS': " << farmaciasConVirus.size() << std::endl << std::endl;

    std::cout << "Listado de farmacias:" << std::endl;
    for (auto farmacia : farmaciasConVirus) {
        std::cout << "  - " << farmacia->getNombre()
            << " (CIF: " << farmacia->getCif()
            << ", Localidad: " << farmacia->getLocalidad() << ")" << std::endl;
    }

    std::cout << std::endl << "========================================" << std::endl << std::endl;

    // ============================================================================
    // 3: Eliminar medicamentos con Cianuro
    // ============================================================================
    std::cout << "3: Eliminacion de medicamentos con Cianuro" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    const int MEDICAMENTO_CIANURO = 9355;
    const int MEDICAMENTO_PRUEBA = 3244;

    std::cout << "Eliminando medicamento ID=" << MEDICAMENTO_CIANURO << " (Cianuro)..." << std::endl;
    bool eliminado1 = sistema.eliminarMedicamento(MEDICAMENTO_CIANURO);

    if (eliminado1) {
        std::cout << "  Medicamento eliminado exitosamente del sistema y de todas las farmacias." << std::endl;
    }
    else {
        std::cout << "  El medicamento no existe en el sistema." << std::endl;
    }

    // Verificar que no está
    PaMedicamento* verificacion1 = sistema.buscarCompuesto(MEDICAMENTO_CIANURO);
    if (verificacion1 == nullptr) {
        std::cout << "  Verificacion: El medicamento ya no esta en el sistema." << std::endl;
    }
    else {
        std::cout << "  Verificacion: Error, el medicamento aun existe." << std::endl;
    }

    std::cout << std::endl;

    std::cout << "Eliminando medicamento ID=" << MEDICAMENTO_PRUEBA << " (Prueba)..." << std::endl;
    bool eliminado2 = sistema.eliminarMedicamento(MEDICAMENTO_PRUEBA);

    if (eliminado2) {
        std::cout << "  Medicamento eliminado exitosamente del sistema y de todas las farmacias." << std::endl;
    }
    else {
        std::cout << "  El medicamento no existe en el sistema." << std::endl;
    }

    // Verificar que no está
    PaMedicamento* verificacion2 = sistema.buscarCompuesto(MEDICAMENTO_PRUEBA);
    if (verificacion2 == nullptr) {
        std::cout << "  Verificacion: El medicamento ya no esta en el sistema." << std::endl;
    }
    else {
        std::cout << "  Verificacion: Error, el medicamento aun existe." << std::endl;
    }

    return 0;
}