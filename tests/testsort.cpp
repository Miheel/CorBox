#include "test.hpp"
#include "sort.hpp"
#include "array.hpp"
#include "generator.hpp"
#include <algorithm>
#include <iostream>

constexpr int DATA = 20000;
size_t iterations = 10;

CASE("quicksort:PivotLast") {
	cor::Array<int> arr(DATA);

	BENCHMARK("QuickSort", iterations, std::generate(arr.begin(), arr.end(), cor::Random())) {
		cor::quickSort(arr.begin(), arr.end());
	}

	for (int i = 1; i < arr.size(); i++)
	{
		REQUIRE(arr[i - 1] <= arr[i]);
		//std::cout << e << ",";
	}
}

CASE("quicksort:LomutoMedianThree") {
	cor::Array<int> arr(DATA);

	BENCHMARK("quickSortLomuto", iterations, std::generate(arr.begin(), arr.end(), cor::Random())) {
		cor::quickSortLomuto(arr.begin(), arr.end());
	}

	for (int i = 1; i < arr.size(); i++)
	{
		REQUIRE(arr[i - 1] <= arr[i]);
		//std::cout << e << ",";
	}
}

CASE("quicksort:insert hybrid") {
	cor::Array<int> arr(DATA);

	BENCHMARK("QuickInsertSort", iterations, std::generate(arr.begin(), arr.end(), cor::Random())) {
		cor::quickInsertSort(arr.begin(), arr.end());
	}

	for (int i = 1; i < arr.size(); i++)
	{
		REQUIRE(arr[i - 1] <= arr[i]);
		//std::cout << e << ",";
	}
}

CASE("instroSort") {
	cor::Array<int> arr(DATA);

	BENCHMARK("introsort", iterations, std::generate(arr.begin(), arr.end(), cor::Random())) {
		cor::introSort(arr.begin(), arr.end());
	}

	for (int i = 1; i < arr.size(); i++)
	{
		REQUIRE(arr[i - 1] <= arr[i]);
		//std::cout << e << ",";
	}
}
