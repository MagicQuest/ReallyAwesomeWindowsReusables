#include "RAWR/Reader.h"

#include <cmath>
#include <iostream>
#include <comdef.h>

namespace RAWR {

	FloatingDataReader::FloatingDataReader(void* p, size_t size, bool loop) : stream(p) {
		this->byteLength = size;
		this->index = 0;
		this->loop = loop;
	}

	size_t FloatingDataReader::getClampedIndex(size_t bytes) {
		return size_t(floor(this->index / double(bytes)) * double(bytes));
	}

	size_t FloatingDataReader::write(OUT void* data, size_t index, size_t bytes) {
		memcpy(data, (const void*)((ULONGLONG)this->stream + index), bytes);
		return bytes;
	}

	FloatingFileReader::FloatingFileReader(HANDLE hFile, size_t start, size_t size, bool loop) : FloatingDataReader(NULL, size, loop) {
		this->hFile = hFile;
		this->start.QuadPart = start;
	}

	size_t FloatingFileReader::write(OUT void* data, size_t index, size_t bytes) {
		DWORD read;
		LARGE_INTEGER i; i.QuadPart = index;
		SetFilePointerEx(this->hFile, i, NULL, FILE_BEGIN);
		if (!ReadFile(this->hFile, data, bytes, &read, NULL) || bytes != read) {
			const DWORD g = GetLastError();
			printf("[FloatingFileReader::write] ReadFile failed. \"%ws\" (%d)\n", _com_error(g).ErrorMessage(), g);
			__debugbreak(); //ts should not happen unless the file has been fucked with!!
		}
		return read;
	}

} //namespace RAWR