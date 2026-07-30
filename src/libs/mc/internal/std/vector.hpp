#pragma once

#include <cstdint>
#include <stdexcept>

namespace mstd
{

template<typename T>
class vector
{
public:
	unsigned int field_0x0 = 0;
	T *start = nullptr;
	T *finish = nullptr;
	T *end_of_storage = nullptr;

	static void __dt(mstd::vector<T> *this__, bool disposing = false);

	T *begin() { return this->start; }
	T *end() { return this->finish; }

	bool empty() { return this->start == this->finish; }

	size_t size()
	{
		return (reinterpret_cast<uintptr_t>(finish) - reinterpret_cast<uintptr_t>(start)) / sizeof(T);
	}

	T &at(size_t i)
	{
		if (i >= size())
			throw std::out_of_range("mstd::vector::at: index out of range");
		return this->start[i];
	}

	const T &at(size_t i) const
	{
		if (i >= size())
			throw std::out_of_range("mstd::vector::at: index out of range");
		return this->start[i];
	}
	
	T &operator[](int i) { return this->start[i]; }
};

} // namespace mc
