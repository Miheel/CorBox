#include "test.hpp"
#include "sort.hpp"
#include "array.hpp"
#include <timer.hpp>
#include "generator.hpp"
#include <algorithm>

constexpr int DATA = 20000;

CASE("quicksort:PivotLast") {
	cor::Array<int> arr(DATA);
	std::generate(arr.begin(), arr.end(), cor::Random());

	BENCHMARK("quickSort", 1) {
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
	std::generate(arr.begin(), arr.end(), cor::Random());

	BENCHMARK("quickSortLomuto", 1) {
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
	std::generate(arr.begin(), arr.end(), cor::Random());

	BENCHMARK("QuickInsertSort", 1) {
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
	std::generate(arr.begin(), arr.end(), cor::Random());

	BENCHMARK("introsort", 1) {
		cor::introSort(arr.begin(), arr.end());
	}

	for (int i = 1; i < arr.size(); i++)
	{
		REQUIRE(arr[i - 1] <= arr[i]);
		//std::cout << e << ",";
	}
}
