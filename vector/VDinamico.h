#pragma once

#include <stdint.h>
#include <cstring>

template<typename T>
class VDinamico
{
public:
	VDinamico();
	VDinamico(uint32_t size);
	VDinamico(const VDinamico<T>& other);
	VDinamico(const VDinamico<T>& other, uint32_t startPos, uint32_t numElements);

	~VDinamico();



private:
	T* buf;
	uint32_t capacity;
	uint32_t size;
};

template<typename T>
inline VDinamico<T>::VDinamico()
	: capacity(1), size(0)
{
	this->buf = new T;
}

template<typename T>
inline VDinamico<T>::VDinamico(uint32_t size)
{
	this->capacity = size * 2;
	this->size = size;
	this->buf = new T[this->capacity];
}

template<typename T>
inline VDinamico<T>::VDinamico(const VDinamico<T>& other)
{
	this->capacity = other.capacity;
	this->size = other.size;
	this->buf = new T[this->capacity];
	memcpy(this->buf, other.buf, other.size * sizeof(T));
}

template<typename T>
inline VDinamico<T>::VDinamico(const VDinamico<T>& other, uint32_t startPos, uint32_t numElements)
{
	this->capacity = numElements * 2;
	this->size = numElements;
	this->buf = new T[this->capacity];
	memcpy(this->buf, other.buf + startPos, numElements * sizeof(T));
}

template<typename T>
inline VDinamico<T>::~VDinamico()
{
	this->capacity = 0;
	this->size = 0;
	this->buf = delete T[];
}
