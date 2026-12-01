#pragma once
#include <stdexcept>

template<class T>
class Nodo {
public:
	T dato;
	Nodo* sig;

	Nodo(T& aDato, Nodo* aSig = 0) :
		dato(aDato), sig(aSig) {
	}
};

template<class T>
class Iterador {
	Nodo<T>* nodo;
	template<class> friend class ListaEnlazada;
public:
	Iterador(Nodo<T>* aNodo) : nodo(aNodo) {}
	bool fin() { return nodo == 0; }
	void siguiente() {
		nodo = nodo->sig;
	}
	T& dato() { return nodo->dato; }
	T& operator*() { return nodo->dato; }
};

template<class T>
class ListaEnlazada {
	Nodo<T>* cabecera, * cola;
	unsigned int size;
public:
	ListaEnlazada() : cabecera(0), cola(0), size(0) {}
	~ListaEnlazada();
	ListaEnlazada(const ListaEnlazada& l);
	ListaEnlazada& operator=(ListaEnlazada& l);
	ListaEnlazada operator+(const ListaEnlazada<T>& l) const;

	Iterador<T> iterador() { return Iterador<T>(cabecera); }
	void insertaInicio(T& dato);
	void insertaFin(T& dato);
	void insertaDelante(Iterador<T>& i, T& dato);
	void insertaDetras(Iterador<T>& i, T& dato);
	void borraInicio();
	void borraFinal();
	void borrar(Iterador<T>& i);
	ListaEnlazada concatena(const ListaEnlazada& l) const;
	T& inicio() { return this->cabecera->dato; }
	T& Fin() { return this->cola->dato; }
	unsigned int tam() { return this->size; }
};



template<class T>
inline ListaEnlazada<T>::~ListaEnlazada()
{
	Nodo<T>* actual = this->cabecera;
	while (actual != nullptr) {
		Nodo<T>* sig = actual->sig;
		delete actual;
		actual = sig;
	}
	this->cabecera = nullptr;
	this->size = 0;
}

template<class T>
inline ListaEnlazada<T>::ListaEnlazada(const ListaEnlazada& l)
	:cabecera(nullptr), cola(nullptr), size(0)
{
	if (l.cabecera == nullptr)
		return;

	Iterador<T> it(l.cabecera);

	// Copiar el primer nodo
	this->cabecera = new Nodo<T>(*it);
	Nodo<T>* actual = this->cabecera;
	size = 1;

	// Avanzar el iterador y copiar el resto
	for (it.siguiente(); !it.fin(); it.siguiente()) {
		actual->sig = new Nodo<T>(*it);
		actual = actual->sig;
		size++;
	}

	this->cola = actual;
}

template<class T>
inline ListaEnlazada<T>& ListaEnlazada<T>::operator=(ListaEnlazada& l)
{
	if (this == &l)
		return *this;

	this->~ListaEnlazada(); // Liberamos los nodos previamente existentes

	if (l.cabecera == nullptr)
		return *this;

	Iterador<T> it(l.cabecera);

	// Copiar el primer nodo
	this->cabecera = new Nodo<T>(*it);
	Nodo<T>* actual = this->cabecera;
	size = 1;

	// Avanzar el iterador y copiar el resto
	for (it.siguiente(); !it.fin(); it.siguiente()) {
		actual->sig = new Nodo<T>(*it);
		actual = actual->sig;
		size++;
	}

	this->cola = actual;

	return *this;
}

template<class T>
inline ListaEnlazada<T> ListaEnlazada<T>::operator+(const ListaEnlazada<T>& l) const
{
	return concatena(l);
}

template<class T>
inline void ListaEnlazada<T>::insertaInicio(T& dato)
{
	Nodo<T>* nuevo = new Nodo<T>(dato, this->cabecera);
	this->cabecera = nuevo;

	this->cola = (this->cola == nullptr) ? nuevo : this->cola;
	size++;
}

template<class T>
inline void ListaEnlazada<T>::insertaFin(T& dato)
{
	Nodo<T>* nuevo = new Nodo<T>(dato);

	if (this->cabecera == nullptr) {
		this->cabecera = this->cola = nuevo;
		size++;
		return;
	}

	this->cola->sig = nuevo;
	this->cola = nuevo;
	size++;
}

template<class T>
inline void ListaEnlazada<T>::insertaDelante(Iterador<T>& i, T& dato)
{
	// Verificar que el iterador sea válido
	if (i.nodo == nullptr) {
		throw std::invalid_argument("Iterador inválido");
	}

	// Si el iterador apunta a la cabecera, insertamos al inicio
	if (i.nodo == this->cabecera) {
		Nodo<T>* nuevo = new Nodo<T>(dato, this->cabecera);
		this->cabecera = nuevo;
		this->cola = (this->cola == nullptr) ? nuevo : this->cola;
		size++;
		return;
	}

	Nodo<T>* actual = this->cabecera;
	while (actual != nullptr && actual->sig != i.nodo) {
		actual = actual->sig;
	}

	// Verificar que el iterador pertenezca a la lista
	if (actual == nullptr) {
		throw std::invalid_argument("El iterador no pertenece a esta lista");
	}

	Nodo<T>* nuevo = new Nodo<T>(dato, i.nodo);
	actual->sig = nuevo;
	size++;
}

template<class T>
inline void ListaEnlazada<T>::insertaDetras(Iterador<T>& i, T& dato)
{
	// Verificar que el iterador sea válido
	if (i.nodo == nullptr) {
		throw std::invalid_argument("Iterador inválido");
	}

	Nodo<T>* nuevo = new Nodo<T>(dato, i.nodo->sig);
	i.nodo->sig = nuevo;
	this->cola = (this->cola == i.nodo) ? nuevo : this->cola;
	size++;
}

template<class T>
inline void ListaEnlazada<T>::borraInicio()
{
	if (this->cabecera == nullptr)
		return;

	Nodo<T>* nodo = this->cabecera;
	this->cabecera = nodo->sig;
	this->cola = (this->cabecera == nullptr) ? nullptr : this->cola;

	delete nodo;
	size--;
}

template<class T>
inline void ListaEnlazada<T>::borraFinal()
{
	if (this->cabecera == nullptr)
		return;

	if (this->cabecera == this->cola) {
		delete this->cabecera;
		this->cabecera = this->cola = nullptr;
		return;
	}

	Nodo<T>* actual = this->cabecera;
	while (actual->sig != this->cola) {
		actual = actual->sig;
	}

	delete this->cola;
	actual->sig = nullptr;
	this->cola = actual;
}

template<class T>
inline void ListaEnlazada<T>::borrar(Iterador<T>& i)
{
	// Verificar que el iterador sea válido
	if (i.nodo == nullptr) {
		throw std::invalid_argument("Iterador inválido");
	}

	if (i.nodo == this->cabecera) {
		Nodo<T>* tmp = this->cabecera;
		this->cabecera = this->cabecera->sig;
		this->cola = (this->cabecera == nullptr) ? nullptr : this->cola;
		delete tmp;
		i.nodo = nullptr;
		return;
	}

	Nodo<T>* actual = this->cabecera;
	while (actual != nullptr && actual->sig != i.nodo) {
		actual = actual->sig;
	}

	// Verificar que el iterador pertenezca a la lista
	if (actual == nullptr) {
		throw std::invalid_argument("El iterador no pertenece a esta lista");
	}

	actual->sig = i.nodo->sig;
	this->cola = (i.nodo == this->cola) ? actual : this->cola;

	delete i.nodo;
	i.nodo = nullptr;
}

template<class T>
inline ListaEnlazada<T> ListaEnlazada<T>::concatena(const ListaEnlazada<T>& l) const
{
	ListaEnlazada<T> resultado;

	if (this->cabecera != nullptr) {
		for (Iterador<T> it = this->cabecera; !it.fin(); it.siguiente()) {
			resultado.insertaFin(*it);
		}
	}

	if (l.cabecera != nullptr) {
		for (Iterador<T> it = l.cabecera; !it.fin(); it.siguiente()) {
			resultado.insertaFin(*it);
		}
	}

	return resultado;
}