// @author Jorge Tudela Guzman jtg00027@red.ujaen.es

#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <vector>
#include "AVL.h"
#include "VDinamico.h"
#include "Farmacia.h"
#include "MediExpress.h"

using namespace std;
using namespace chrono;

VDinamico<Farmacia> leerFarmacias(const string& nombreFichero, int limite = -1) {
    VDinamico<Farmacia> farmacias;
    ifstream fichero(nombreFichero);

    if (!fichero.is_open()) {
        cerr << "Error: No se pudo abrir el fichero " << nombreFichero << endl;
        return farmacias;
    }

    string linea;
    int contador = 0;

    while (getline(fichero, linea) && (limite == -1 || contador < limite)) {
        stringstream ss(linea);
        string cif, provincia, localidad, nombre, direccion, codPostal;

        getline(ss, cif, ';');
        getline(ss, provincia, ';');
        getline(ss, localidad, ';');
        getline(ss, nombre, ';');
        getline(ss, direccion, ';');
        getline(ss, codPostal, ';');

        Farmacia f(cif, provincia, localidad, nombre, direccion, codPostal);
        farmacias.insert(f);
        contador++;
    }

    fichero.close();
    return farmacias;
}

template<typename T>
T* busquedaLineal(VDinamico<T>& vector, const T& elemento) {
    for (uint32_t i = 0; i < vector.tamlog(); i++) {
        if (vector[i] == elemento) {
            return &vector[i];
        }
    }
    return nullptr;
}

#define PRUEBA1
#define PRUEBA2

int main() {
#ifdef PRUEBA1
    cout << "=====================================================" << endl;
    cout << "  PROGRAMA DE PRUEBA I: BUSQUEDA EFICIENTE DE FARMACIAS" << endl;
    cout << "=====================================================" << endl;
    cout << endl;

    // ===================================================================
    // PASO 1: Leer todas las farmacias y añadirlas al arbol AVL
    // ===================================================================
    cout << "[PASO 1] Leyendo todas las farmacias y anadiendo al AVL..." << endl;

    AVL<Farmacia> arbolAVL;
    VDinamico<Farmacia> todasFarmacias = leerFarmacias("farmacias.csv");

    for (uint32_t i = 0; i < todasFarmacias.tamlog(); i++) {
        arbolAVL.insertaNodo(todasFarmacias[i]);
    }

    cout << "   - Farmacias cargadas en AVL: " << arbolAVL.numElementos() << endl;
    cout << endl;

    // ===================================================================
    // PASO 2: Crear vector dinamico con todas las farmacias
    // ===================================================================
    cout << "[PASO 2] Vector dinamico con todas las farmacias creado." << endl;
    cout << "   - Farmacias en vector: " << todasFarmacias.tamlog() << endl;
    cout << endl;

    // ===================================================================
    // PASO 3: Leer las 500 primeras farmacias y guardar sus CIFs
    // ===================================================================
    cout << "[PASO 3] Leyendo las 500 primeras farmacias..." << endl;

    VDinamico<string> cifsABuscar;
    for (uint32_t i = 0; i < 500 && i < todasFarmacias.tamlog(); i++) {
        cifsABuscar.insert(todasFarmacias[i].getCif());
    }

    cout << "   - CIFs almacenados para busqueda: " << cifsABuscar.tamlog() << endl;
    cout << endl;

    // ===================================================================
    // PASO 4: Busqueda en el arbol AVL y medir tiempo
    // ===================================================================
    cout << "[PASO 4] Realizando busqueda de 500 CIFs en el AVL..." << endl;

    int encontradosAVL = 0;
    auto inicioAVL = high_resolution_clock::now();

    for (uint32_t i = 0; i < cifsABuscar.tamlog(); i++) {
        Farmacia farmaciaTemp;
        farmaciaTemp.setCif(cifsABuscar[i]);

        Farmacia* resultado = arbolAVL.buscaIt(farmaciaTemp);
        if (resultado != nullptr)
            encontradosAVL++;
    }

    auto finAVL = high_resolution_clock::now();
    auto duracionAVL = duration_cast<microseconds>(finAVL - inicioAVL);

    cout << "   - Farmacias encontradas: " << encontradosAVL << endl;
    cout << "   - Tiempo de busqueda en AVL: " << duracionAVL.count() << " microsegundos" << endl;
    cout << endl;

    // ===================================================================
    // PASO 5: Busqueda lineal en vector dinamico y medir tiempo
    // ===================================================================
    cout << "[PASO 5] Realizando busqueda lineal de 500 CIFs en el vector..." << endl;

    int encontradosVector = 0;
    auto inicioVector = high_resolution_clock::now();

    for (uint32_t i = 0; i < cifsABuscar.tamlog(); i++) {
        Farmacia farmaciaTemp;
        farmaciaTemp.setCif(cifsABuscar[i]);

        Farmacia* resultado = busquedaLineal(todasFarmacias, farmaciaTemp);
        if (resultado != nullptr)
            encontradosVector++;
    }

    auto finVector = high_resolution_clock::now();
    auto duracionVector = duration_cast<microseconds>(finVector - inicioVector);

    cout << "   - Farmacias encontradas: " << encontradosVector << endl;
    cout << "   - Tiempo de busqueda lineal: " << duracionVector.count() << " microsegundos" << endl;
    cout << endl;

    // ===================================================================
    // PASO 6: Comparacion de tiempos
    // ===================================================================
    cout << "=====================================================" << endl;
    cout << "  COMPARACION DE TIEMPOS" << endl;
    cout << "=====================================================" << endl;
    cout << "Busqueda en AVL:     " << duracionAVL.count() << " microsegundos" << endl;
    cout << "Busqueda lineal:     " << duracionVector.count() << " microsegundos" << endl;

    if (duracionAVL.count() < duracionVector.count()) {
        double mejora = ((double)duracionVector.count() / duracionAVL.count());
        cout << "MEJORA: El AVL es " << mejora << "x mas rapido" << endl;
    }
    else {
        cout << "El vector lineal fue mas rapido en este caso." << endl;
    }
    cout << endl;

    // ===================================================================
    // PASO 7: Mostrar altura del arbol AVL
    // ===================================================================
    cout << "=====================================================" << endl;
    cout << "  INFORMACION DEL ARBOL AVL" << endl;
    cout << "=====================================================" << endl;
    cout << "Numero de elementos: " << arbolAVL.numElementos() << endl;
    cout << "Altura del arbol:    " << arbolAVL.altura() << endl;
    cout << endl;

    // ===================================================================
    // PASO 8: Recorrer en Inorden y mostrar las 100 primeras farmacias
    // ===================================================================
    cout << "=====================================================" << endl;
    cout << "  RECORRIDO INORDEN (100 primeras farmacias)" << endl;
    cout << "=====================================================" << endl;

    VDinamico<Farmacia*> inorden = arbolAVL.recorreInorden();

    for (uint32_t i = 0; i < 100 && i < inorden.tamlog(); i++) {
        Farmacia* f = inorden[i];
        cout << i + 1 << ". CIF: " << f->getCif()
            << " | Nombre: " << f->getNombre()
            << " | Localidad: " << f->getLocalidad()
            << " | Provincia: " << f->getProvincia() << endl;
    }

    cout << endl;
    cout << "=====================================================" << endl;
    cout << "  FIN DEL PROGRAMA" << endl;
    cout << "=====================================================" << endl;
#endif
#ifdef PRUEBA2
    cout << "=====================================================" << endl;
    cout << "  PROGRAMA DE PRUEBA II: MEDIEXPRESS" << endl;
    cout << "=====================================================" << endl;
    cout << endl;

    // ===================================================================
    // INICIALIZACION: Cargar medicamentos, laboratorios y farmacias
    // ===================================================================
    cout << "[INICIALIZACION] Cargando datos desde ficheros..." << endl;
    cout << endl;

    MediExpress sistema("pa_medicamentos.csv", "laboratorios.csv", "farmacias.csv");

    cout << endl;

    // ===================================================================
    // PASO 1: Crear vector buffer con los CIF solicitados
    // ===================================================================
    cout << "=====================================================" << endl;
    cout << "  PASO 1: CREAR VECTOR BUFFER CON CIF" << endl;
    cout << "=====================================================" << endl;

    vector<string> cif = {
        "37656422V", "46316032N", "77092934Q", "33961602D", "B62351861",
        "B62351861", "B65828113", "46138599R", "35069965W", "37579913Y",
        "37682300C", "37643742X", "46112335A", "47980171D", "38116138D",
        "46315600V", "37640233C", "37931842N", "33964303L", "35022080A",
        "B66046640", "E66748344", "47640201W", "B66621954", "46121385Z",
        "X6806622W", "46046390E"
    };

    cout << "   - CIF almacenados en buffer: " << cif.size() << endl;
    cout << endl;

    // ===================================================================
    // PASO 2: Verificar disponibilidad de OXIDO DE MAGNESIO (ID=3640)
    // ===================================================================
    cout << "=====================================================" << endl;
    cout << "  PASO 2: VERIFICAR OXIDO DE MAGNESIO (ID=3640)" << endl;
    cout << "=====================================================" << endl;
    cout << endl;

    int farmaciasConProducto = 0;
    int farmaciasSinProducto = 0;
    int farmaciasNoEncontradas = 0;

    for (const string& cifFarmacia : cif) {
        Farmacia* farmacia = sistema.buscarFarmacia(cifFarmacia);

        if (farmacia == nullptr) {
            cout << "   [ERROR] Farmacia " << cifFarmacia
                << " no encontrada en el sistema" << endl;
            farmaciasNoEncontradas++;
            continue;
        }

        // Verificar si la farmacia dispensa el medicamento con ID=3640
        PaMedicamento* medicamento = sistema.buscarCompuesto(3640);

        if (medicamento == nullptr)
            continue;

        // Verificar si la farmacia ya lo tiene
        bool yaDispensa = false;
        VDinamico<PaMedicamento*>& medicamentos = farmacia->getDispense();

        for (uint32_t i = 0; i < medicamentos.tamlog(); i++) {
            if (medicamentos[i]->getIdNum() == 3640) {
                yaDispensa = true;
                break;
            }
        }

        if (yaDispensa) {
            cout << "   [OK] Farmacia " << cifFarmacia
                << " ya dispensa el producto" << endl;
            farmaciasConProducto++;
        }
        else {
            cout << "   [PEDIDO] Farmacia " << cifFarmacia
                << " no tiene el producto." << endl;
            sistema.suministrarFarmacia(farmacia, 3640);
            farmaciasSinProducto++;
        }
    }

    cout << endl;
    cout << "---------------------------------------------------" << endl;
    cout << "  RESUMEN DE VERIFICACION" << endl;
    cout << "---------------------------------------------------" << endl;
    cout << "   - Farmacias que ya tenian el producto: " << farmaciasConProducto << endl;
    cout << "   - Farmacias a las que se hizo pedido:  " << farmaciasSinProducto << endl;
    cout << "   - Farmacias no encontradas:            " << farmaciasNoEncontradas << endl;
    cout << endl;

    // ===================================================================
    // PASO 3: Buscar laboratorios que trabajen con MAGNESIO
    // ===================================================================
    cout << "=====================================================" << endl;
    cout << "  PASO 3: BUSCAR LABORATORIOS CON MAGNESIO" << endl;
    cout << "=====================================================" << endl;
    cout << endl;

    ListaEnlazada<Laboratorio*> labsMagnesio = sistema.buscarLabs("MAGNESIO");

    cout << "   - Total de laboratorios encontrados: " << labsMagnesio.tam() << endl;
    cout << endl;

    if (labsMagnesio.tam() > 0) {
        cout << "---------------------------------------------------" << endl;
        cout << "  LISTADO DE LABORATORIOS" << endl;
        cout << "---------------------------------------------------" << endl;

        Iterador<Laboratorio*> it = labsMagnesio.iterador();
        int contador = 1;

        while (!it.fin()) {
            Laboratorio* lab = it.dato();
            cout << contador << ". " << lab->getNombreLab()
                << " (ID: " << lab->getId() << ") - "
                << lab->getLocalidad() << endl;
            it.siguiente();
            contador++;
        }
        cout << endl;
    }
    else {
        cout << "   No se encontraron laboratorios que trabajen con MAGNESIO" << endl;
        cout << endl;
    }

    cout << "=====================================================" << endl;
    cout << "  FIN DEL PROGRAMA" << endl;
    cout << "=====================================================" << endl;
#endif

    return 0;
}