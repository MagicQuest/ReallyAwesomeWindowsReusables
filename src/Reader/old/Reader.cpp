#include "public/Reader.h"

#include <iostream>

//void Reader::setBounds(size_t start, size_t end) {
//	this->start = start;
//	this->end = end;
//}

DataReader::DataReader(void* p, size_t size, bool loop) : stream(p), loop(loop) {
	this->byteLength = size;
	this->index = 0;
};

size_t DataReader::get(OUT void* data, size_t bytes) {
	size_t actuallyRead = min(this->byteLength - this->index, bytes);
	if (this->loop && actuallyRead == 0) { //assuming aligned!
		this->index = 0;
		actuallyRead = min(this->byteLength - this->index, bytes);
		if (actuallyRead != bytes) { //a really small file?
			__debugbreak();
		}
	}
	memcpy(data, this->stream, actuallyRead);
	return actuallyRead;
}

size_t DataReader::next(OUT void* data, size_t bytes, size_t step) {
	size_t actuallyRead = this->get(data, bytes);
	this->index += actuallyRead*step;
	return actuallyRead;
}

template<typename T>
T DataReader::nextPrimitive() {
	static_assert(sizeof(T) <= sizeof(void*));
	T instance;
	if (this->next(&instance, sizeof(T)) != sizeof(T)) {
		__debugbreak();
	}
	return instance;
}

//returns the amount of bytes written
template<typename T>
size_t DataReader::nextType(OUT T* type) {
	return this->next(type, sizeof(T));
}

FileReader::FileReader(HANDLE hFile, size_t size, bool loop) : DataReader(NULL, size, loop) {
	this->hFile = hFile;
	this->start.QuadPart = NULL;
}

size_t FileReader::get(OUT void* data, size_t bytes) {
	DWORD actuallyRead;
	LARGE_INTEGER temp; temp.QuadPart = this->index;
	if (!ReadFile(this->hFile, data, bytes, &actuallyRead, NULL) || actuallyRead != bytes) {
		if (actuallyRead > 0) {
			printf("[FileReader::get] Unaligned read? Just read %d out of %d bytes!\n", actuallyRead, bytes);
		}
		if (this->loop) {
			SetFilePointerEx(this->hFile, start, NULL, FILE_BEGIN);
			this->index = this->start.QuadPart;
		}
	}
	return actuallyRead;
}

size_t FileReader::next(OUT void* data, size_t bytes, size_t step) {
	size_t actuallyRead = this->get(data, bytes);
	this->index += actuallyRead*step;
	return actuallyRead;
}