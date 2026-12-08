#ifndef SEARCH_HPP
#define SEARCH_HPP

#include "utility.hpp"
#include "iter.hpp"
#include <algorithm>
#include "types.hpp"

namespace cor
{

	template <typename Iter, typename T, class Comp = cor::Equal<int>>
	Iter linSearch(Iter first, Iter last, T value, Comp comp = Comp())
	{
		for (; first != last; first++)
		{
			if (comp(value, *first))
			{
				return first;
			}
		}
		return last;
	}

	template <typename Iter, typename T, class Comp = cor::Equal<int>>
	Iter binSearch(Iter first, Iter last, T value, Comp comp = Comp())
	{
		Iter mid;
		for (; first < last;)
		{
			mid = first + cor::distance(first, last) / 2;

			if (value < *mid)
			{
				last = mid - 1;
			}
			else if (value > *mid)
			{
				first = mid + 1;
			}
			else
			{
				return mid;
			}
		}
		return last;
	}

}

#endif // !SEARCH_HPP
