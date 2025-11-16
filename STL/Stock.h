#pragma once

#include <iostream>

class PaMedicamento;

class Stock
{
private:
    int id_PaMed;
    int num_stock;
    PaMedicamento* number;

public:
    Stock() : id_PaMed(0), num_stock(0), number(nullptr) {}

    Stock(int id, int stock = 0, PaMedicamento* med = nullptr)
        : id_PaMed(id), num_stock(stock), number(med) {
    }

    // Getters
    int getIdPaMed() const { return id_PaMed; }
    int getNumStock() const { return num_stock; }
    PaMedicamento* getNumber() const { return number; }

    // Setters
    void setIdPaMed(int id) { id_PaMed = id; }
    void setNumStock(int stock) { num_stock = stock; }
    void setNumber(PaMedicamento* med) { number = med; }

    void incrementarStock(int cantidad) {
        num_stock += cantidad;
    }

    void decrementarStock(int cantidad) {
        if (num_stock >= cantidad) {
            num_stock -= cantidad;
        }
    }
    
    bool operator<(const Stock& other) const {
        return id_PaMed < other.id_PaMed;
    }

    friend std::ostream& operator<<(std::ostream& os, const Stock& stock) {
        os << "Stock[ID_Med: " << stock.id_PaMed
            << ", Cantidad: " << stock.num_stock << "]";
        return os;
    }
};