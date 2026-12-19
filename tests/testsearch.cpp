#include "test.hpp"

#include "search.hpp"
#include "array.hpp"

CASE("Search:linear") {
	cor::Array<int> arr{ 57, 63, 32, 65, 41, 98, 99, 10, 15, 40, 16, 31, 5, 46, 56, 95, 64, 84, 86, 29, 1, 33, 87, 3, 8, 9, 52, 21, 53, 73, 60, 7, 66, 36, 77, 69, 50, 72, 58, 4, 51, 6, 19, 71, 43, 13, 42, 34, 39, 75, 92, 18, 49, 45, 35, 96, 2, 28, 14, 70, 82, 55, 20, 26, 67, 79, 68, 48, 22, 37, 61, 23, 78, 80, 89, 83, 27, 91, 94, 81, 85, 17, 100, 62, 44, 47, 88, 93, 38, 12, 74, 90, 11, 59, 25, 30, 24, 97, 76, 54 };

	auto found = cor::linSearch(arr.begin(), arr.end(), 57);
	REQUIRE(*found = 56);

	found = cor::linSearch(arr.begin(), arr.end(), 20);
	REQUIRE(*found = 20);

	found = cor::linSearch(arr.begin(), arr.end(), 54);
	REQUIRE(*found = 54);

	found = cor::linSearch(arr.begin(), arr.end(), 103);
	REQUIRE(*found != 103);
}

CASE("Search:Binary") {
	cor::Array<int> arr{ 57, 63, 32, 65, 41, 98, 99, 10, 15, 40, 16, 31, 5, 46, 56, 95, 64, 84, 86, 29, 1, 33, 87, 3, 8, 9, 52, 21, 53, 73, 60, 7, 66, 36, 77, 69, 50, 72, 58, 4, 51, 6, 19, 71, 43, 13, 42, 34, 39, 75, 92, 18, 49, 45, 35, 96, 2, 28, 14, 70, 82, 55, 20, 26, 67, 79, 68, 48, 22, 37, 61, 23, 78, 80, 89, 83, 27, 91, 94, 81, 85, 17, 100, 62, 44, 47, 88, 93, 38, 12, 74, 90, 11, 59, 25, 30, 24, 97, 76, 54 };

	auto found = cor::binSearch(arr.begin(), arr.end(), 57);
	REQUIRE(*found = 56);

	found = cor::binSearch(arr.begin(), arr.end(), 20);
	REQUIRE(*found = 20);

	found = cor::binSearch(arr.begin(), arr.end(), 54);
	REQUIRE(*found = 54);

	found = cor::binSearch(arr.begin(), arr.end(), 103);
	REQUIRE(*found != 103);
}
