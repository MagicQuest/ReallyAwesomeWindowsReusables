#include "public/Reader.h"

#include <cmath>

FloatingDataReader::FloatingDataReader(void* p, size_t size, bool loop) : stream(p), loop(loop) {
	this->byteLength = size;
	this->index = 0;
}

size_t FloatingDataReader::get(OUT void* data, size_t bytes) {
	size_t floored = size_t(floor(this->index/double(bytes))*double(bytes));
	DWORD actuallyRead = min(this->byteLength - floored, bytes);
	if (this->loop && actuallyRead == 0) { //assuming aligned!
		this->index = 0;
		actuallyRead = min(this->byteLength, bytes);
		if (actuallyRead != bytes) { //a really small file?
			__debugbreak();
		}
	}
	memcpy(data, this->stream, actuallyRead);
	return actuallyRead;
}

size_t FloatingDataReader::next(OUT void* data, size_t bytes, double step) {
	size_t actuallyRead = this->get(data, bytes);
	this->index += actuallyRead * step;
	return actuallyRead;
}

template<typename T>
T FloatingDataReader::nextPrimitive() {
	static_assert(sizeof(T) <= sizeof(void*));
	T instance;
	if (this->next(&instance, sizeof(T)) != sizeof(T)) {
		__debugbreak();
	}
	return instance;
}

template<typename T>
size_t FloatingDataReader::nextType(OUT T* type) {
	return this->next(type, sizeof(T));
}