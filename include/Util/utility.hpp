#ifndef UTILITY_HPP
#define UTILITY_HPP

#include "type_traits.hpp"
#include "types.hpp"

namespace cor
{

	template <typename T>
	constexpr cor::RemoveReference_T<T> &&isMovable(T &&t) noexcept
	{
		return static_cast<cor::RemoveReference_T<T> &&>(t);
	}

	template <typename T>
	constexpr T &&forward(cor::RemoveReference_T<T> &&t) noexcept
	{
		return static_cast<T &&>(t);
	}

	template <class T>
	constexpr T &&forward(cor::RemoveReference_T<T> &t) noexcept
	{
		return static_cast<T &&>(t);
	}

	template <typename T>
	constexpr void moveSwap(T &first, T &second) noexcept
	{
		T temp(isMovable(first));
		first = isMovable(second);
		second = isMovable(temp);
	}

	template <typename T>
	constexpr void swap(T &first, T &second) noexcept
	{
		auto temp = first;
		first = second;
		second = temp;
	}

	template <typename Iter>
	constexpr void iterSwap(Iter first, Iter second)
	{
		cor::moveSwap(*first, *second);
	}

	template <class T, usize N>
	constexpr void swap(T (&a)[N], T (&b)[N]) noexcept
	{
		auto tmp_a = a, tmp_b = b;
		for (usize i = 0; i < N; i++)
		{
			iterSwap(tmp_a++, tmp_b++);
		}
	}

	template <class T, class U = T>
	constexpr T exchange(T &obj, U &&new_value)
	{
		auto old_val = isMovable(obj);
		obj = forward<U>(new_value);
		return old_val;
	}

	template <class T = void>
	struct Less
	{
		bool operator()(const T& lhs, const T& rhs) {
			return lhs < rhs;
		}
	};

	template <class T = void>
	struct Greater
	{
		bool operator()(const T& lhs, const T& rhs) {
			return lhs > rhs;
		}
	};

	template <class T = void>
	struct Equal
	{
		bool operator()(const T& lhs, const T& rhs) {
			return lhs == rhs;
		}
	};

	template <class T = void>
	struct Plus
	{
		T operator()(const T &a, const T &b) const
		{
			return a + b;
		}
	};

	template <class T = void>
	struct Minus
	{
		T operator()(const T &a, const T &b) const
		{
			return a - b;
		}
	};

	template <class T = void>
	struct Multiply
	{
		T operator()(const T &a, const T &b) const
		{
			return a * b;
		}
	};

} // !namespace cor

#endif // !UTILITY_HPP
