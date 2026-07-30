#pragma once

#include "detail/sp_counted_impl.hpp"

namespace mc_boost
{

template<typename T>
class shared_ptr
{
public:
	T *ptr;
	detail::sp_counted_impl<T> *detail;
	
	shared_ptr()
		: ptr(nullptr)
		, detail(nullptr)
	{
	}

	shared_ptr(const shared_ptr<T> &obj)
		: ptr(obj.ptr)
		, detail(obj.detail)
	{
		if (detail)
			detail->use_count++;
	}
	
	shared_ptr(T *ptr)
		: ptr(ptr)
		, detail(new detail::sp_counted_impl<T>(ptr))
	{
	}

	~shared_ptr()
	{
		// 解放必要なし
	}

	void release()
	{
		if (!detail)
			return;

		detail->use_count--;
		if (detail->use_count == 0)
			delete detail;

		ptr = nullptr;
		detail = nullptr;
	}

	int get_use_count() const noexcept
	{
		return detail ? detail->use_count : -1;
	}

	void set_use_count(int use_count) noexcept
	{
		if (detail)
			detail->use_count = use_count;
	}
	
	void init(T *ptr, detail::sp_counted_impl<T> *detail = nullptr) noexcept
	{
		this->ptr = ptr;
		this->detail = detail;
	}
	
	T* get() noexcept { return ptr; }
	const T* get() const noexcept { return ptr; }

	T& operator*() noexcept { return *ptr; }
	const T& operator*() const noexcept { return *ptr; }

	T* operator->() noexcept { return ptr; }
	const T* operator->() const noexcept { return ptr; }

	explicit operator bool() const noexcept { return ptr != nullptr; }
	
	shared_ptr<T> &operator=(const shared_ptr<T> &obj)
	{
		if (this == &obj)
			return *this;

		if (detail)
		{
			detail->use_count--;
			if (detail->use_count == 0)
				delete detail;
		}

		ptr = obj.ptr;
		detail = obj.detail;
		if (detail)
			detail->use_count++;

		return *this;
	}
};

template<typename T, typename U>
shared_ptr<T> dynamic_pointer_cast(const shared_ptr<U>&);

template<typename T, typename U>
shared_ptr<T> static_pointer_cast(const shared_ptr<U>&);

} // namespace mc_boost
