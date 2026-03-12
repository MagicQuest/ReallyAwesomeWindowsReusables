#include "RAWR/Reader.h"

#include <iostream>
#include <comdef.h>

namespace RAWR {

	//void Reader::setBounds(size_t start, size_t end) {
	//	this->start = start;
	//	this->end = end;
	//}

	//oh wait you can't do this with templates lol

	//template<typename K>
	//void Reader<K>::pushIndex(K newIndex) {
	//	this->indices.push_back(this->index);
	//	this->index = newIndex;
	//}
	//
	//template<typename K>
	//void Reader<K>::popIndex() {
	//	this->index = this->indices[this->indices.size() - 1];
	//	this->indices.pop_back();
	//}

	DataReader::DataReader(void* p, size_t size, bool loop) : stream(p) {
		this->byteLength = size;
		this->index = 0;
		this->loop = loop;
	};

	size_t DataReader::getClampedIndex(size_t bytes) {
		return this->index;
	}

	size_t DataReader::write(OUT void* data, size_t index, size_t bytes) {
		memcpy(data, (const void*)((ULONGLONG)this->stream + index), bytes);
		return bytes;
	}

	FileReader::FileReader(HANDLE hFile, size_t start, size_t size, bool loop) : DataReader(NULL, size, loop) {
		this->hFile = hFile;
		this->start.QuadPart = start;
	}

	size_t FileReader::write(OUT void* data, size_t index, size_t bytes) {
		DWORD read;
		LARGE_INTEGER i; i.QuadPart = index;
		SetFilePointerEx(this->hFile, i, NULL, FILE_BEGIN);
		if (!ReadFile(this->hFile, data, bytes, &read, NULL) || bytes != read) {
			const DWORD g = GetLastError();
			printf("[FileReader::write] ReadFile failed. \"%ws\" (%d)\n", _com_error(g).ErrorMessage(), g);
			__debugbreak(); //ts should not happen unless the file has been fucked with!!
		}
		return read;
	}

} //namespace RAWR