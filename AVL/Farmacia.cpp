#include "Farmacia.h"
#include "MediExpress.h"

PaMedicamento* Farmacia::buscaMedicam(int id_num)
{
    for (uint32_t i = 0; i < dispense.tamlog(); i++) {
        if (dispense[i]->getIdNum() == id_num) {
            return dispense[i];
        }
    }
    return nullptr;
}

void Farmacia::pedidoMedicam(int id_num)
{
    if (linkMedi != nullptr) {
        linkMedi->suministrarFarmacia(this, id_num);
    }
}