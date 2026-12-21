#ifndef TYPE_TRAITS_HPP
#define TYPE_TRAITS_HPP

#include <cstddef>
#include <type_traits>
#include "types.hpp"

namespace cor
{

	template <typename T>
	struct RemoveReference
	{
		typedef T Type;
	};

	template <typename T>
	struct RemoveReference<T &>
	{
		typedef T Type;
	};

	template <typename T>
	struct RemoveReference<T &&>
	{
		typedef T Type;
	};

	template <typename T>
	using RemoveReference_T = typename RemoveReference<T>::Type;

	template <typename T, typename D>
	struct addPointer
	{
		typedef T *Type;
	};

	template <typename T, typename D>
	using addPointer_T = typename addPointer<T, D>::Type;

	template <class T>
	struct RemoveExtent
	{
		typedef T Type;
	};

	template <class T>
	struct RemoveExtent<T[]>
	{
		typedef T Type;
	};

	template <class T, usize N>
	struct RemoveExtent<T[N]>
	{
		typedef T Type;
	};

	template <typename T>
	using RemoveExtent_T = typename RemoveExtent<T>::Type;

	template<class T>
	struct RemoveConst
	{
		typedef T Type;
	};

	template<class T>
	struct RemoveConst<const T>
	{
		typedef T Type;
	};

	template<typename T>
	using RemoveConst_T = typename RemoveConst<T>::Type;

	template <bool B, class T = void>
	struct EnableIf
	{
	};

	template <class T>
	struct EnableIf<true, T>
	{
		typedef T Type;
	};

	template <bool B, class T = void>
	using EnableIf_T = typename EnableIf<B, T>::Type;

	template <class T, T val>
	struct IntegralConstant
	{
		typedef T value_type;
		typedef IntegralConstant type;

		constexpr static T value = val;

		constexpr operator value_type() const noexcept
		{
			return value;
		}

		constexpr value_type operator()() const noexcept
		{
			return value;
		}
	};

	template <bool B>
	using BoolConstant = IntegralConstant<bool, B>;

	using TrueType = BoolConstant<true>;
	using FalseType = BoolConstant<false>;


	template<class T, class U>
	struct IsSame :FalseType
	{
	};

	template<class T>
	struct IsSame<T, T> :TrueType
	{
	};
	
	template< class T, class U>
	inline constexpr bool IsSame_v = IsSame<T, U>::value;

	template<class T>
	struct IsIntegral
		: BoolConstant<IsSame_v<bool, RemoveConst_T<T>>  \
		|| IsSame_v<char, RemoveConst_T<T>>			  \
		|| IsSame_v<signed char, RemoveConst_T<T>>		  \
		|| IsSame_v<unsigned char, RemoveConst_T<T>>	  \
		|| IsSame_v<short int, RemoveConst_T<T>>		  \
		|| IsSame_v<unsigned short int, RemoveConst_T<T>>\
		|| IsSame_v<int, RemoveConst_T<T>>				  \
		|| IsSame_v<unsigned int, RemoveConst_T<T>>	  \
		|| IsSame_v<long int, RemoveConst_T<T>>		  \
		|| IsSame_v<unsigned long int, RemoveConst_T<T>> \
		|| IsSame_v<long long int, RemoveConst_T<T>>	  \
		|| IsSame_v<unsigned long long int, RemoveConst_T<T>>>
	{
	};

	template <class T>
	inline constexpr bool IsIntegral_v = IsIntegral<T>::value;

	template<class T>
	struct IsFloating
		: BoolConstant<IsSame_v<float, RemoveConst_T<T>> \
		|| IsSame_v<double, RemoveConst_T<T>>			 \
		|| IsSame_v<long double, RemoveConst_T<T>>>
	{
	};

	template <class T>
	inline constexpr bool IsFloating_v = IsFloating<T>::value;
	
	template <class T>
	struct IsArray : FalseType
	{
	};

	template <class T>
	struct IsArray<T[]> : TrueType
	{
	};

	template <class T, usize N>
	struct IsArray<T[N]> : TrueType
	{
	};

	template <class T>
	inline constexpr bool IsArray_T = IsArray<T>::value;

	template <class T>
	struct IsPointer : FalseType
	{
	};

	template <class T>
	struct IsPointer<T *> : TrueType
	{
	};

	template <class T>
	struct IsPointer<const T *> : TrueType
	{
	};

	template <class T>
	struct IsPointer<T *const> : TrueType
	{
	};

	template <class T>
	inline constexpr bool IsPtr_V = IsPointer<T>::value;

	template <class T, class... Types>
	struct IsPresent
	{
		inline static constexpr bool value = (cor::IsSame_v<T, Types> || ...);
	};

	template <class T, class... Types>
	inline constexpr bool IsPresent_v = IsPresent<T, Types...>::value;

	template <class T, class... Rest>
	struct index_of
	{
	};

	template <class T, class... Rest>
	struct index_of<T, T, Rest...>
	{
		static constexpr size_t value = 0;
	};

	template <class T, class U, class... Rest>
	struct index_of<T, U, Rest...>
	{
		static constexpr size_t value = std::is_same_v<T, U> ? 0 : 1 + index_of<T, Rest...>::value;
	};

	template <class T, class... Rest>
	static constexpr size_t index_of_v = index_of<T, Rest...>::value;

	template <size_t Index, typename... Types>
	struct TypeAt;

	template <size_t Idx, class First, class... Rest>
	struct TypeAt<Idx, First, Rest...>
	{
		using type = typename TypeAt<Idx - 1, Rest...>::type;
	};

	template <class First, class... Rest>
	struct TypeAt<0, First, Rest...>
	{
		using type = First;
	};

	template <size_t Index, typename... Types>
	using TypeAt_t = typename TypeAt<Index, Types...>::type;

	template <size_t Len, class... Types>
	struct alignedUnion
	{
		static constexpr size_t aligned_value = max_of({alignof(Types)...});
		static constexpr size_t size_value = max_of({Len, sizeof(Types)...});
		struct Type
		{
			alignas(aligned_value) char ch[size_value];
		};
	};

	template <size_t Len, class... Types>
	using alignedUnion_t = typename alignedUnion<Len, Types...>::Type;

} // !namespace cor

#endif // !TYPE_TRAITS_HPP
