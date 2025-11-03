#pragma once

#include <algorithm>
#include "VDinamico.h"

template <typename U>
class NodoAVL {
public:
	NodoAVL<U>* izq, * der;
	U dato;
	char bal;

	NodoAVL(const U& ele) : izq(0), der(0), bal(0), dato(ele) {}
};

template <typename T>
class AVL {
public:
	AVL() : raiz(0), m_elementos(0) {}
	~AVL() { deleteHelper(raiz); }

	unsigned int numElementos() { return this->m_elementos; }
	unsigned int altura() { return alturaAVL(raiz); }

	bool insertaNodo(const T& dato) { this->m_elementos++; return inserta(raiz, dato); }
	bool inserta(const T& dato) { this->m_elementos++; return inserta(raiz, dato); }

	T* buscaRec(const T& dato) { return buscaRecursiva(raiz, dato); }
	T* buscaIt(const T& dato);

	VDinamico<T*> recorreInorden();

private:
	NodoAVL<T>* copyHelper(const NodoAVL<T>* current);
	void deleteHelper(const NodoAVL<T>* current);

	AVL<T>& operator=(const AVL<T>& origen);

	unsigned int alturaAVL(NodoAVL<T>* nodo);
	void rotDer(NodoAVL<T>*& p);
	void rotIzq(NodoAVL<T>*& p);

	bool inserta(NodoAVL<T>*& c, const T& dato);
	T* buscaRecursiva(NodoAVL<T>* nodo, const T& dato);
	void inorden(NodoAVL<T>* nodo, VDinamico<T*>&);

private:
	NodoAVL<T>* raiz;
	unsigned int m_elementos;
};

template<typename T>
inline T* AVL<T>::buscaIt(const T& dato)
{
	NodoAVL<T>* current = raiz;

	std::cout << dato << std::endl;

	while (current != nullptr) {
		if (dato == current->dato) {
			return &current->dato;
		}
		else if (dato < current->dato) {
			current = current->izq;
		}
		else {
			current = current->der;
		}
	}

	return nullptr;
}

template<typename T>
inline VDinamico<T*> AVL<T>::recorreInorden()
{
	VDinamico<T*> v;
	inorden(raiz, v);
	return v;
}

template<typename T>
inline NodoAVL<T>* AVL<T>::copyHelper(const NodoAVL<T>* current)
{
	if (current == nullptr) {
		return nullptr;
	}

	NodoAVL<T>* nodoNuevo = new NodoAVL<T>(current->dato);

	nodoNuevo->izq = copyHelper(current->izq);
	nodoNuevo->der = copyHelper(current->der);
	nodoNuevo->bal = current->bal;

	return nodoNuevo;
}

template<typename T>
inline void AVL<T>::deleteHelper(const NodoAVL<T>* current)
{
	if (current == nullptr)
		return;

	deleteHelper(current->izq);
	deleteHelper(current->der);

	delete current;
}

template<typename T>
inline AVL<T>& AVL<T>::operator=(const AVL<T>& origen)
{
	if (this != &origen) {
		deleteHelper(raiz);
		raiz = copyHelper(origen.raiz);
		m_elementos = origen.m_elementos;
	}
	return *this;
}

template<typename T>
inline unsigned int AVL<T>::alturaAVL(NodoAVL<T>* nodo)
{
	if (nodo == nullptr) {
		return 0;
	}

	unsigned int der = alturaAVL(nodo->der);
	unsigned int izq = alturaAVL(nodo->izq);

	return 1 + std::max(der, izq);
}

template<typename T>
inline void AVL<T>::rotIzq(NodoAVL<T>*& p)
{
	if (p == nullptr || p->izq == nullptr) return;

	NodoAVL<T>* q = p;
	NodoAVL<T>* l = q->izq;

	p = l;
	q->izq = l->der;
	l->der = q;

	q->bal--;
	if (l->bal > 0) q->bal -= l->bal;
	l->bal--;
	if (q->bal < 0) l->bal -= -q->bal;
}

template<typename T>
inline void AVL<T>::rotDer(NodoAVL<T>*& p)
{
	if (p == nullptr || p->der == nullptr) return;

	NodoAVL<T>* q = p;
	NodoAVL<T>* r = q->der;

	p = r;
	q->der = r->izq;
	r->izq = q;

	q->bal++;
	if (r->bal < 0) q->bal += -r->bal;
	r->bal++;
	if (q->bal > 0) r->bal += q->bal;
}

template<typename T>
inline bool AVL<T>::inserta(NodoAVL<T>*& c, const T& dato)
{
	NodoAVL<T>* p = c;
	int deltaH = 0;

	if (!p) {
		p = new NodoAVL<T>(dato);
		c = p;
		deltaH = 1;
	}
	else if (dato > p->dato) {
		if (inserta(p->der, dato)) {
			p->bal--;
			if (p->bal == -1) {
				deltaH = 1;
			}
			else if (p->bal == -2) {
				if (p->der->bal == 1) {
					rotIzq(p->der);
				}
				rotDer(c);
			}
		}
	}
	else if (dato < p->dato) {
		if (inserta(p->izq, dato)) {
			p->bal++;
			if (p->bal == 1) {
				deltaH = 1;
			}
			else if (p->bal == 2) {
				if (p->izq->bal == -1) {
					rotDer(p->izq);
				}
				rotIzq(c);
			}
		}
	}

	return deltaH;
}

template<typename T>
inline T* AVL<T>::buscaRecursiva(NodoAVL<T>* nodo, const T& dato)
{
	if (nodo == nullptr)
		return nullptr;

	if (nodo->dato == dato)
		return &nodo->dato;

	if (dato > nodo->dato)
		return buscaRecursiva(nodo->der, dato);

	if (dato < nodo->dato)
		return buscaRecursiva(nodo->izq, dato);

	return nullptr;
}

template<typename T>
inline void AVL<T>::inorden(NodoAVL<T>* nodo, VDinamico<T*>& v)
{
	if (nodo == nullptr)
		return;

	inorden(nodo->izq, v);
	v.insert(&nodo->dato);
	inorden(nodo->der, v);
}