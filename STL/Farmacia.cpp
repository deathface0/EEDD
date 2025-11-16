#include "Farmacia.h"
#include "MediExpress.h"

int Farmacia::buscarMedicamID(int id_num) const
{
    Stock temp(id_num);
    auto it = order.find(temp);

    if (it != order.end()) {
        return it->getNumStock();
    }
    return 0;
}

int Farmacia::comprarMedicam(int id_num, int cantidad, PaMedicamento*& result)
{
    result = nullptr;

    int stockInicial = buscarMedicamID(id_num);

    if (stockInicial >= cantidad) {
        Stock temp(id_num);
        auto it = order.find(temp);

        if (it != order.end()) {
            Stock stockActualizado = *it;
            order.erase(it);
            stockActualizado.decrementarStock(cantidad);
            order.insert(stockActualizado);
            
            result = stockActualizado.getNumber();
        }

        return stockInicial;
    }

    // Si no hay suficiente stock, hacer un pedido
    int cantidadNecesaria = cantidad - stockInicial;
    pedidoMedicam(id_num, cantidadNecesaria);

    Stock temp(id_num);
    auto it = order.find(temp);

    if (it != order.end()) {
        Stock stockActualizado = *it;
        order.erase(it);
        stockActualizado.decrementarStock(cantidad);
        order.insert(stockActualizado);

        result = stockActualizado.getNumber();
    }

    return stockInicial;
}

void Farmacia::pedidoMedicam(int id_num, int cantidad)
{
    if (linkMedi != nullptr) {
        linkMedi->suministrarFarmacia(this, id_num, cantidad);
    }
}

void Farmacia::nuevoStock(int id_num, int cantidad)
{
    // Buscar si ya existe el stock
    Stock temp(id_num);
    auto it = order.find(temp);

    if (it != order.end()) {
        Stock stockActualizado = *it;
        order.erase(it);
        stockActualizado.incrementarStock(cantidad);
        order.insert(stockActualizado);
    }
    else {
        PaMedicamento* med = nullptr;
        if (linkMedi != nullptr) {
            med = linkMedi->buscarCompuesto(id_num);
        }
        Stock nuevoStock(id_num, cantidad, med);
        order.insert(nuevoStock);
    }
}

void Farmacia::eliminarStock(int id_num)
{
    Stock temp(id_num);
    order.erase(temp);
}

std::vector<PaMedicamento*> Farmacia::buscarMedicamNombre(const std::string& nombre) const
{
    std::vector<PaMedicamento*> resultados;

    // Recorrer todos los stocks de la farmacia
    for (const auto& stock : order) {
        PaMedicamento* med = stock.getNumber();

        if (med != nullptr && med->getNombre().find(nombre) != std::string::npos) {
            resultados.push_back(med);
        }
    }

    return resultados;
}