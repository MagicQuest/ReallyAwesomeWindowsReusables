#pragma once

//hold on Reader class could have virtual pure getIndex, getPtr functions or sumn like that and the children can implement le index like i did in rust

#include <windows.h>
#include <vector>

namespace RAWR {

	template<typename K>
	class Reader {
	protected:
		std::vector<K> indices;
		K index;
		size_t byteLength;
		bool loop;

		virtual size_t write(OUT void* data, size_t index, size_t bytes) = 0;
	public:
		size_t read(OUT void* data, size_t bytes) {
			size_t floored = this->getClampedIndex(bytes);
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
			return this->write(data, this->getClampedIndex(bytes), actuallyRead);
		}

		size_t next(OUT void* data, size_t bytes, K step = 1) {
			size_t actuallyRead = this->read(data, bytes);
			this->index += bytes * step;
			return actuallyRead;
		}

		//virtual void* getData() = 0;
		virtual size_t getClampedIndex(size_t bytes) = 0;

		template <typename T>
		T nextPrimitive(bool bigendian = false) {
			static_assert(sizeof(T) <= sizeof(void*));
			T instance;
			if (this->next(&instance, sizeof(T)) != sizeof(T)) {
				__debugbreak();
			}
			T temp = 0;
			if (bigendian) {
				//FUCK
				/*switch (sizeof(T)) {
					case sizeof(BYTE):
						//just return lol
						break;
					case sizeof(WORD) :
						instance = (instance & 0xff) << 8 | (instance >> 8);
						break;
					case sizeof(DWORD):
						instance = (instance & 0xff) << 24 | ((instance >> 8) & 0xff) << 16 | ((instance >> 16) & 0xff) << 8 | (instance >> 24);
						break;
					case sizeof(ULONGLONG):
						__debugbreak();
						instance = (instance & 0xff) << 56 | ((instance >> 8) & 0xff) << 48 | ((instance >> 16) & 0xff) << 32 | ((instance >> 24) & 0xff) << 24 | ((instance >> 32) & 0xff) << 16 | ((instance >> 48) & 0xff) << 8 | (instance >> 56);
						break;
				}*/
				//for (int i = 0; i < sizeof(T)*8; i+=8) {
				//	temp |= ((instance >> i) & 0xff) << ((sizeof(T) * 8) - (i));
				//}
				for (int i = 0; i < sizeof(T) * 8; i += 8) {
					temp |= ((instance >> i) & 0xff) << ((sizeof(T) * 8) - (i + 8));
				}
				instance = temp;
			}
			return instance;
		}

		template<typename T>
		size_t nextType(OUT T* type) {
			return this->next(type, sizeof(T));
		}

		K inline getIndex() {
			return this->index;
		}

		void inline setIndex(K newIndex) {
			this->index = newIndex;
		}

		void pushIndex(K newIndex) {
			this->indices.push_back(this->index);
			this->index = newIndex;
		}

		void popIndex() {
			this->index = this->indices[this->indices.size() - 1];
			this->indices.pop_back();
		}

		void inline skip(K amount) {
			this->index += amount;
		}

		bool inline eof() {
			return this->index >= this->byteLength;
		}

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
	public:
		DataReader(void* p, size_t size, bool loop);

		size_t getClampedIndex(size_t bytes) override;

		virtual size_t write(OUT void* data, size_t index, size_t bytes) override;
	};

	class FileReader : public DataReader {
		HANDLE hFile;
		LARGE_INTEGER start;
	public:
		FileReader(HANDLE hFile, size_t start, size_t size, bool loop);

		void inline setStart(size_t start) {
			this->start.QuadPart = start;
		}

		virtual size_t write(OUT void* data, size_t index, size_t bytes) override;
	};

	class FloatingDataReader : public Reader<double> {
	protected:
		void* stream;
	public:
		FloatingDataReader(void* p, size_t size, bool loop);

		size_t getClampedIndex(size_t bytes) override;

		virtual size_t write(OUT void* data, size_t index, size_t bytes) override;
	};

	class FloatingFileReader : public FloatingDataReader {
		HANDLE hFile;
		LARGE_INTEGER start;
	public:
		FloatingFileReader(HANDLE hFile, size_t start, size_t size, bool loop);

		void inline setStart(size_t start) {
			this->start.QuadPart = start;
		}

		virtual size_t write(OUT void* data, size_t index, size_t bytes) override;
	};

} //namespace RAWR