#ifndef SORT_HPP
#define SORT_HPP

#include <cmath>
#include "utility.hpp"
#include "iter.hpp"

namespace cor
{
	const int ISORT_MAX = 32;

	template <class Iter>
	void radix(Iter first, Iter last)
	{
	}

	template <class Iter, typename Comp = cor::Less<int>>
	void insertionSort(Iter first, Iter last, Comp comp = Comp())
	{
		for (auto it = first + 1; it != last; it++)
		{
			auto val = *it;
			auto jt = it;
			for (; (jt != first) && comp(val, *(jt - 1)); jt--)
			{
				*jt = *(jt - 1);
			}
			*jt = val;
		}
	}

	template <typename Iter>
	void selectionSort(Iter first, Iter last)
	{
		for (auto It = first; It != last; It++)
		{
			int min = *It;
			auto Jt = ++It;
			for (; Jt != last; Jt++)
			{
				if (min < *Jt)
				{
					min = *Jt;
				}
			}
			cor::swap(min, *Jt);
		}
	}

	template <class Iter>
	void merg(Iter first, Iter mid, Iter last)
	{
		cor::Array<int> left(first, mid), right(mid, last);
		auto l = left.begin();
		auto r = right.begin();
		int i = 0;
		while (l != left.end() && r != right.end())
		{
			auto val = *l <= *r ? l++ : r++;
			first[i++] = *val;
		}

		while (l != left.end())
		{
			first[i++] = *l++;
		}
		while (r != right.end())
		{
			first[i++] = *r++;
		}

		// std::vector<int> left(first, mid);
		// auto l = left.begin();
		// auto r = mid;
		// auto dest = first;
		// int i = 0;
		// while (l != left.end() && r != last)
		//{
		//	auto val = *l <= *r ? std::exchange(*l++, *dest) : std::exchange(*r++, *dest);
		//	*dest++ = val;
		// }
		// while (l != left.end())
		//{
		//	*dest++ = *l++;
		// }
	}

	template <class Iter>
	void mergInplace(Iter first, Iter mid, Iter last)
	{
	}

	template <class Iter>
	void mergsort(Iter first, Iter last)
	{
		if (last - first > 1)
		{
			auto mid = cor::next(first, (last - first) / 2);
			mergsort(first, mid);
			mergsort(mid, last);
			merg(first, mid, last);
		}
	}

	template <typename RandomIt, typename Comp = cor::Less<int>>
	RandomIt medianOfThree(RandomIt first, RandomIt last, Comp comp = Comp())
	{
		auto mid = first + (cor::distance(first, last) / 2);

		if (comp(*last, *first))
			cor::iterSwap(first, last);

		if (comp(*mid, *first))
			cor::iterSwap(first, mid);

		if (comp(*last, *mid))
			cor::iterSwap(mid, last);

		cor::iterSwap(mid, last);
		return last;
	}

	template <typename RandIt, typename P, typename Comp = Less<int>>
	RandIt simplePartition(RandIt first, RandIt last, const P pivot, Comp comp = Comp())
	{
		using Value = typename std::iterator_traits<RandIt>::value_type;
		cor::Array<Value> tmp;

		for (auto it = first; it != last; it++)
		{
			if (comp(*it, pivot))
			{
				tmp.pushBack(*it);
			}
		}

		auto middle = first + tmp.size();

		for (auto it = first; it != last; it++)
		{
			if (!comp(*it, pivot))
			{
				tmp.pushBack(*it);
			}
		}

		cor::usize i = 0;
		for (auto it = first; it != last; it++)
		{
			*it = tmp[i++];
		}

		return middle;
	}

	template <typename RandIt, typename Comp = cor::Less<int>>
	RandIt lomutoPartition(RandIt first, RandIt last, Comp comp)
	{
		if (first == last)
			return first;

		// auto pivot = std::prev(last);
		// auto pivot = (last += -1);
		auto pivot = --last;
		auto low = first;
		for (auto next = first; next != pivot; next++)
		{
			if (comp(*next, *pivot))
			{
				cor::iterSwap(low, next);
				++low;
			}
		}
		cor::iterSwap(low, pivot);
		return low;
	}

	template <typename RandIt, typename Comp = cor::Less<int>>
	void quickSort(RandIt first, RandIt last, Comp comp = Comp())
	{
		if (first < last)
		{
			auto middle = lomutoPartition(first, last, comp);
			quickSort(first, cor::prev(middle), comp);
			quickSort(cor::next(middle), last, comp);
		}
	}

	template <typename RandIt, typename Comp = cor::Less<int>>
	void quickSortLomuto(RandIt first, RandIt last, Comp comp = Comp())
	{
		auto low = first;
		auto high = last;
		while (low < high)
		{
			medianOfThree(low, cor::prev(high), comp);
			auto middle = lomutoPartition(low, high, comp);

			// sort only the smaller of the partiotions first
			// tail recurtion auxillary space gose from O(n) to O(logn) in worst case

			if (cor::distance(low, middle) < cor::distance(cor::next(middle), high))
			{
				quickSortLomuto(low, middle, comp);
				low = cor::next(middle);
			}
			else
			{
				quickSortLomuto(cor::next(middle), high, comp);
				high = middle;
			}
		}
	}

	template <typename RandIt, typename Comp = cor::Less<int>>
	void quickInsertSort(RandIt first, RandIt last, Comp comp = Comp())
	{
		auto low = first;
		auto high = last;
		while (low < high)
		{
			if ((high - low) <= ISORT_MAX)
			{
				insertionSort(low, high, comp);
				return;
			}
			else
			{
				medianOfThree(low, cor::prev(high));
				auto middle = lomutoPartition(low, high, comp);

				if (cor::distance(low, middle) < cor::distance(cor::next(middle), high))
				{
					quickInsertSort(low, middle, comp);
					low = cor::next(middle);
				}
				else
				{
					quickInsertSort(cor::next(middle), high, comp);
					high = middle;
				}
			}
		}
	}

	template <typename RandIt, typename Comp = cor::Less<int>>
	void introSort_impl(RandIt first, RandIt last, cor::usize depth, Comp comp = Comp())
	{
		auto low = first;
		auto high = last;
		while (low < high)
		{
			if ((high - low) <= ISORT_MAX)
			{
				insertionSort(low, high);
				break;
			}
			else if(depth == 0)//maxdeapths == 0)
			{
				//heapsort
				return;
			}
			depth--;
			
			// auto pivot = *cor::prev(high);
			medianOfThree(low, cor::prev(high));
			auto middle = lomutoPartition(low, high, comp);

			// sort only the smaller of the partiotions first
			// tail recurtion auxillary space gose from O(n) to O(logn) in worst case

			if (cor::distance(low, middle) < cor::distance(cor::next(middle), high))
			{
				introSort_impl(low, middle, depth, comp);
				low = cor::next(middle);
			}
			else
			{
				introSort_impl(cor::next(middle), high, depth, comp);
				high = middle;
			}
		}
	}

	template <typename RandIt>
	void introSort(RandIt first, RandIt last)
	{
		cor::usize maxdepth = std::floor(std::log2(cor::distance(first, last))) * 2;

		introSort_impl(first, last, maxdepth);

	}
} // !namespace cor

#endif // !SORT_HPP
