#pragma once

#include <stdint.h>
#include <cstring>
#include <algorithm>
#include <stdexcept>

template<typename T>
class VDinamico
{
public:
	VDinamico() 
		: capacity(1), m_size(0), resize_index(2), buf(new T[1]) {};
	VDinamico(uint32_t size) 
		: capacity(size * 2), m_size(size), resize_index(2), buf(new T[capacity]) {};
	VDinamico(const VDinamico<T>& other);
	VDinamico(const VDinamico<T>& other, uint32_t startPos, uint32_t numElements);
	~VDinamico();

	VDinamico& operator=(const VDinamico& other);
	T& operator[](uint32_t index);
	const T& operator[](uint32_t index) const;

	void insert(const T& val, uint32_t index = UINT32_MAX);
	void erase(uint32_t index = UINT32_MAX);
	void ordenar();

	uint32_t tamlog() const { return this->m_size; }

private:
	uint32_t capacity;
	uint32_t m_size;
	uint8_t resize_index;
	T* buf;
};

template<typename T>
inline VDinamico<T>::VDinamico(const VDinamico<T>& other)
    : capacity(other.capacity), m_size(other.m_size), resize_index(other.resize_index), buf(new T[capacity])
{
    std::copy(other.buf, other.buf + other.m_size, buf);
}

template<typename T>
inline VDinamico<T>::VDinamico(const VDinamico<T>& other, uint32_t startPos, uint32_t numElements)
    : capacity(numElements * 2), m_size(numElements), resize_index(other.resize_index), buf(new T[capacity])
{
    if (startPos + numElements > other.m_size)
        throw std::out_of_range("VDinamico subrange constructor out of range");

    std::copy(other.buf + startPos, other.buf + startPos + numElements, buf);
}

template<typename T>
inline VDinamico<T>::~VDinamico()
{
	delete[] this->buf;
}

template <typename T>
inline VDinamico<T>& VDinamico<T>::operator=(const VDinamico& other)
{
	if (this != &other) {
		delete[] this->buf;
		this->capacity = other.capacity;
		this->m_size = other.m_size;
		this->resize_index = other.resize_index;
		this->buf = new T[other.capacity];  // CORREGIDO: era other.size
		std::copy(other.buf, other.buf + other.m_size, this->buf);
	}
	return *this;
}

template <typename T>
inline T& VDinamico<T>::operator[](uint32_t index)
{
	return this->buf[index];
}

template <typename T>
inline const T& VDinamico<T>::operator[](uint32_t index) const
{
	return this->buf[index];
}

template <typename T>
inline void VDinamico<T>::insert(const T& val, uint32_t index)
{
	// CORREGIDO: Eliminada la comprobación errónea de size == 0
	index = (index == UINT32_MAX) ? this->m_size : index;

	if (index > this->m_size)
    	throw std::out_of_range("VDinamico insertion out of range");
	
	if (this->m_size >= this->capacity) {
		this->capacity *= this->resize_index;
		T* temp = new T[this->capacity];
		std::copy(this->buf, this->buf + this->m_size, temp);
		delete[] this->buf;
		this->buf = temp;
	}

	for (uint32_t i = this->m_size; i > index; i--) {  // CORREGIDO: uint32_t en vez de int
		this->buf[i] = this->buf[i - 1];
	}

	this->buf[index] = val;
	this->m_size++;
}

template <typename T>
inline void VDinamico<T>::erase(uint32_t index)
{
	if (this->m_size == 0) 
		throw std::out_of_range("VDinamico is empty");

	index = (index == UINT32_MAX) ? this->m_size - 1 : index;

	if (index >= this->m_size)
    	throw std::out_of_range("VDinamico erase out of range");
	
	for (uint32_t i = index; i < this->m_size - 1; i++) {  // CORREGIDO: uint32_t en vez de int
		this->buf[i] = this->buf[i + 1];
	}
	
	this->m_size--;

	if (this->m_size < this->capacity / this->resize_index && this->capacity > 1) {
		this->capacity /= this->resize_index;
		T* temp = new T[this->capacity];
		std::copy(this->buf, this->buf + this->m_size, temp);
		delete[] this->buf;
		this->buf = temp;
	}
}

template <typename T>
inline void VDinamico<T>::ordenar()
{
	std::sort(this->buf, this->buf + this->m_size);
}