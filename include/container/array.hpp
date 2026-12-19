#ifndef ARRAY_HPP
#define ARRAY_HPP

#include "buffer.hpp"
#include "range.hpp"
#include "utility.hpp"
#include <initializer_list>
#include <iostream>
#include "types.hpp"
#include <algorithms.hpp>

namespace cor
{

	template <typename T>
	class Array
	{
	public:
		// constructors
		constexpr Array() : buffer(0) {}
		constexpr Array(cor::usize size)
			: buffer(size), currentSize(size)
		{
		}
		constexpr Array(cor::usize size, const T &val)
			: Array(size)
		{
			for (usize i = 0; i < size; i++)
			{
				this->buffer[i] = val;
			}
		}
		constexpr Array(const T *source, cor::usize size)
			: buffer(source, size), currentSize(size)
		{
		}
		constexpr Array(const T *first, const T *last)
			: Array(first, last - first)
		{
		}
		constexpr Array(const Array &rhs) // copy constructor
			: Array(rhs.data(), rhs.size())
		{
		}
		constexpr Array(Array &&rhs) noexcept
		{ // move constructor
			this->swap(rhs);
		}
		constexpr Array(std::initializer_list<T> init)
			: buffer(init), currentSize(init.size())
		{
		}

		// Assign
		constexpr Array &operator=(const Array &rhs)
		{ // copy assign
			auto temp(rhs);
			this->swap(temp);
			return *this;
		}
		constexpr Array &operator=(Array &&rhs) noexcept
		{ // move assign
			this->swap(rhs);
			return *this;
		}

		// Access
		constexpr T &operator[](cor::usize index) { return buffer[index]; }
		constexpr const T &operator[](cor::usize index) const { return buffer[index]; }

		constexpr T &at(cor::usize index) { return buffer[index]; }
		constexpr const T &at(cor::usize index) const { return buffer[index]; }

		T& back() { return *(end() - 1); }
		const T& back() const { return *(end() - 1); }

		T& front() { return *begin(); }
		const T& front() const { return *begin(); }

		constexpr T *data() { return buffer.data(); }
		constexpr const T *data() const { return buffer.data(); }

		constexpr Buffer<T> &getBuffer() { return buffer; }
		constexpr const Buffer<T> &getBuffer() const { return buffer; }

		// Capacity
		constexpr cor::usize size() const { return currentSize; }
		constexpr bool empty() { return currentSize == 0 ? true : false; }
		constexpr cor::usize capacity() { return buffer.size(); }
		constexpr void reserve(cor::usize newSize)
		{
			if (newSize > this->capacity())
			{
				realoc(newSize);
			}
		}
		constexpr void shrinkToFit()
		{
			realoc(currentSize);
		}

		// Modifiers
		constexpr void clear()
		{
			for (auto &e : buffer)
			{
				e = T();
			}
			currentSize = 0;
		}
		constexpr void pushBack(const T &value)
		{
			if (this->size() == this->capacity())
			{
				expand();
			}
			buffer[currentSize++] = value;
		}
		constexpr void pushBack(T &&value)
		{
			if (this->size() == this->capacity())
			{
				expand();
			}
			buffer[currentSize++] = cor::isMovable(value);
		}
		constexpr void popBack() { --currentSize; }

		void resize(cor::usize newSize)
		{
			resize(newSize, T{});
		}

		void resize(cor::usize newSize, const T& value) 
		{
			if (newSize > capacity())
			{
				reserve(newSize);
			}

			if (newSize > currentSize)
			{
				for (size_t i = currentSize; i < newSize; i++)
				{
					buffer[i] = value;
				}
			}
			currentSize = newSize;
		}


		// Iterators
		constexpr const T *begin() const { return buffer.begin(); }
		constexpr const T *end() const { return buffer.begin() + currentSize; }

		constexpr T *begin() { return buffer.begin(); }
		constexpr T *end() { return buffer.begin() + currentSize; }

		constexpr Slice<T> slice()
		{
			return Slice<T>(this->begin(), this->end());
		}
		constexpr Slice<T> slice(usize first, usize last)
		{
			return Slice<T>(this->begin() + first, this->begin() + last);
		}

		~Array()
		{
			currentSize = 0;
		}

		constexpr void swap(Array &other)
		{
			this->buffer.swap(other.buffer);
			cor::swap(this->currentSize, other.currentSize);
		}

	private:
		constexpr void realoc(cor::usize newSize)
		{
			cor::usize newCapacity = newSize;
			if (newSize == 0)
			{
				newCapacity = 1;
			}
			
			Buffer<T> newBuffer(newCapacity);
			for (usize i = 0; i < currentSize; i++)
			{
				newBuffer[i] = buffer[i];
			}
			buffer.swap(newBuffer);
		}

		void expand()
		{
			cor::usize newCapacity = capacity();
			if (capacity() == 0)
			{
				newCapacity = 1;
			}
			newCapacity = newCapacity << 2;

			reserve(newCapacity);
		}
		Buffer<T> buffer;
		cor::usize currentSize = 0;
	};

	template <class T>
	void PrintArr(const Array<T> &arr)
	{
		for (auto &e : arr)
		{
			std::cout << e << ", ";
		}
		std::cout << "\n";
	}

	template <class T>
	void PrintArr(const Array<Array<T>> &arr)
	{

		for (usize row = 0; row < arr.size(); row++)
		{
			for (usize col = 0; col < arr[row].size(); col++)
			{
				std::cout << arr[row][col] << ", ";
			}
			std::cout << "\n";
		}
	}

	template <class T>
	bool operator==(const cor::Array<T> &lhs, const cor::Array<T> &rhs)
	{
		if (lhs.size() != rhs.size())
		{
			return false;
		}
		for (size_t i = 0; i < lhs.size(); i++)
		{
			if (lhs[i] != rhs[i])
			{
				return false;
			}
		}
		return true;
	}

} // !namespace cor

#endif // !ARRAY_HPP
