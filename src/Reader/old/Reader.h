#pragma once

//hold on Reader class could have virtual pure getIndex, getPtr functions or sumn like that and the children can implement le index like i did in rust

#include <windows.h>

template<typename K>
class Reader {
protected:
	K index;
	size_t byteLength;

	virtual size_t write(OUT void* data, size_t index, size_t bytes) = 0;
public:
	size_t read(OUT void* data, size_t bytes) {
		size_t floored = this->getIndex();
		size_t actuallyRead = min(this->byteLength - floored, bytes);
		if (this->loop && actuallyRead != bytes) {
			if (actuallyRead > 0) {
				printf("[Reader::read] Unaligned read? Only could read %d out of %d bytes (looping back to beginning)!\n", actuallyRead, bytes);
			}
			this->index = 0;
			actuallyRead = min(this->byteLength, bytes);
			if (actuallyRead != bytes) { //a really small file?
				__debugbreak();
			}
		}
		return this->write(data, this->getIndex(), actuallyRead);
	}

	size_t next(OUT void* data, size_t bytes, K step) {
		size_t actuallyRead = this->read(data, bytes);
		this->index += bytes*step;
		return actuallyRead;
	}

	virtual void* getData() = 0;
	virtual size_t getIndex() = 0;

	void inline setByteLength(size_t newLength) {
		this->byteLength = newLength;
	}
	//void setBounds(size_t start, size_t end);
};

//template<typename T>
//class DataReader {
//	void* stream;
//	T index;
//public:
//	DataReader(void* p, T size) : stream(p), byteLength(size) {};
//
//	virtual DWORD next(OUT void* data, size_t bytes) {
//		DWORD actuallyRead = min(this->byteLength - this->index, bytes);
//		memcpy(data, this->stream, actuallyRead);
//		this->index += actuallyRead;
//		return actuallyRead;
//	}
//};

class DataReader : public Reader<size_t> {
protected:
	void* stream;
	bool loop;
public:
	DataReader(void* p, size_t size, bool loop);

	//returns the amount of bytes written
	virtual size_t get(OUT void* data, size_t bytes);

	//returns the amount of bytes written
	virtual size_t next(OUT void* data, size_t bytes, size_t step = 1);

	template<typename T>
	T nextPrimitive();

	//returns the amount of bytes written
	template<typename T>
	size_t nextType(OUT T* type);
};

class FileReader : public DataReader {
	HANDLE hFile;
	LARGE_INTEGER start;
public:
	FileReader(HANDLE hFile, size_t size, bool loop);

	void inline setStart(size_t start) {
		this->start.QuadPart = start;
	}

	//returns the amount of bytes written
	size_t get(OUT void* data, size_t bytes);

	//returns the amount of bytes written
	size_t next(OUT void* data, size_t bytes, size_t step = 1);
};

class FloatingDataReader : public Reader<double> {
protected:
	void* stream;
	bool loop;
public:
	FloatingDataReader(void* p, size_t size, bool loop);

	//returns the amount of bytes written
	virtual size_t get(OUT void* data, size_t bytes);

	//returns the amount of bytes written
	virtual size_t next(OUT void* data, size_t bytes, double step = 1.0);

	template<typename T>
	T nextPrimitive();

	//returns the amount of bytes written
	template<typename T>
	size_t nextType(OUT T* type);
};