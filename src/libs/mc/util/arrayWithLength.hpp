#pragma once

namespace mc
{

template<typename T>
class arrayWithLength
{
public:
	T *data;
	unsigned int length;

    T &operator[](unsigned int index) { return data[index]; }
    T &get(unsigned int index) { return data[index]; }
};

} // namespace mc
