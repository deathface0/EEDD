#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "VDinamico.h"

int main(int argc, const char* argv[]) {
    VDinamico<int> v();

    std::ifstream is;
    std::stringstream  columnas;
    std::string fila;
    int contador = 0;

    std::string id_number = "";
    std::string id_alpha = "";
    std::string nombre = "";

    is.open("../data/pa_medicamentos.csv"); //carpeta de proyecto
    if (is.good()) {

        clock_t t_ini = clock();

        while (getline(is, fila)) {

            //�Se ha le�do una nueva fila?
            if (fila != "") {

                columnas.str(fila);

                //formato de fila: id_number;id_alpha;nombre;

                getline(columnas, id_number, ';'); //leemos caracteres hasta encontrar y omitir ';'
                getline(columnas, id_alpha, ';');
                getline(columnas, nombre, ';');


                fila = "";
                columnas.clear();

                std::cout << ++contador
                    << " Medicamento: ( Id_number=" << id_number
                    << " id_alpha=" << id_alpha << " Nombre=" << nombre
                    << ")" << std::endl;
            }
        }

        is.close();

        std::cout << "Tiempo de lectura: " << ((clock() - t_ini) / (float)CLOCKS_PER_SEC) << " segs." << std::endl;
    }
    else {
        std::cout << "Error de apertura en archivo" << std::endl;
    }


    return 0;
}

