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
		: capacity(1), size(0), resize_index(2), buf(new T) {};
	VDinamico(uint32_t size) 
		: capacity(size * 2), size(size), resize_index(2), buf(new T[capacity]) {};
	VDinamico(const VDinamico<T>& other);
	VDinamico(const VDinamico<T>& other, uint32_t startPos, uint32_t numElements);
	~VDinamico();

	VDinamico& operator=(const VDinamico& other);
	T& operator[](uint32_t index);

	void insert(const T& val, uint32_t index = UINT_MAX);
	void erase(uint32_t index = UINT_MAX);

private:
	uint32_t capacity;
	uint32_t size;
	uint8_t resize_index;
	T* buf;
};






template<typename T>
inline VDinamico<T>::VDinamico(const VDinamico<T>& other)
    : capacity(other.capacity), size(other.size), resize_index(other.resize_index), buf(new T[capacity])
{
    std::copy(other.buf, other.buf + other.size, buf);
}

template<typename T>
inline VDinamico<T>::VDinamico(const VDinamico<T>& other, uint32_t startPos, uint32_t numElements)
    : capacity(numElements * 2), size(numElements), resize_index(other.resize_index), buf(new T[capacity])
{
    if (startPos + numElements > other.size)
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
		this->size = other.size;
		this->resize_index = other.resize_index;
		this->buf = new T[other.size];
		std::copy(other.buf, other.buf + other.size, this->buf);
	}
	return *this;
}

template <typename T>
inline T& VDinamico<T>::operator[](uint32_t index)
{
	return this->buf[index];
}

template <typename T>
inline void VDinamico<T>::insert(const T& val, uint32_t index)
{
	if (this->size == 0) 
		throw std::out_of_range("VDinamico is empty");
	
	index = (index == UINT_MAX) ? this->size : index;

	if (index > this->size)
    	throw std::out_of_range("VDinamico insertion out of range");
	
	if (this->size >= this->capacity) {
		this->capacity *= this->resize_index;
		T* temp = new T[this->capacity];
		std::copy(this->buf, this->buf + this->size, temp);
		delete[] this->buf;
		this->buf = temp;
	}

	for (int i = this->size; i > index; i--) {
		this->buf[i] = this->buf[i - 1];
	}

	this->buf[index] = val;
	this->size++;
}

template <typename T>
inline void VDinamico<T>::erase(uint32_t index)
{
	if (this->size == 0) 
		throw std::out_of_range("VDinamico is empty");

	index = (index == UINT_MAX) ? this->size - 1 : index;

	if (index >= this->size)
    	throw std::out_of_range("VDinamico erase out of range");
	
	for (int i = index; i < this->size - 1; i++) {
		this->buf[i] = this->buf[i + 1];
	}
	
	this->size--;

	if (this->size < this->capacity / this->resize_index) {
		this->capacity /= this->resize_index;
		T* temp = new T[this->capacity];
		std::copy(this->buf, this->buf + this->size, temp);
		delete[] this->buf;
		this->buf = temp;
	}
}