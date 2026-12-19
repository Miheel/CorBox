#include "test.hpp"
#include "array.hpp"
#include "utility.hpp"
#include "types.hpp"

CASE("Array:CTOR n Access") {
	cor::Array<int> defarr;

	REQUIRE(defarr.size() == 0);
	REQUIRE(defarr.empty());

	cor::Array<int> arr(5);
	REQUIRE(arr.size() == 5);
	REQUIRE(arr.capacity() == 5);

	for (auto &e : arr)
	{
		REQUIRE(e == 0);
	}
	REQUIRE(arr.capacity() == 5);

	cor::Array<int> varr(5, 10);
	for (auto& e : varr)
	{
		REQUIRE(e == 10);
	}
	REQUIRE(varr.size() == 5);
	REQUIRE(varr.capacity() == 5);

	cor::usize intarr[5] = { 1,2,3,4,5 };
	cor::Array<cor::usize> inta(intarr, 5);
	for (cor::usize i = 0; i < inta.size(); i++)
	{
		REQUIRE(inta[i] == i + 1);
	}

	cor::Array<cor::usize> rarr(inta.begin(), inta.end());
	for (cor::usize i = 0; i < rarr.size(); i++)
	{
		REQUIRE(rarr[i] == i + 1);
	}

	cor::Array<cor::usize> carr(rarr);
	for (cor::usize i = 0; i < carr.size(); i++)
	{
		REQUIRE(rarr[i] == carr[i]);
	}

	cor::Array<cor::usize> marr(cor::isMovable(carr));
	for (cor::usize i = 0; i < marr.size(); i++)
	{
		REQUIRE(marr[i] == i + 1);
	}
	REQUIRE(carr.size() == 0);
	REQUIRE(carr.capacity() == 0);

	cor::Array<cor::usize> inarr({ 1,2,3,4,5,6 });
	REQUIRE(inarr.size() == 6);
	REQUIRE(inarr.capacity() == 6);
	for (cor::usize i = 0; i < inarr.size(); i++)
	{
		REQUIRE(inarr[i] == i + 1);
	}
}

CASE("Array:Assign n Equals") {
	cor::Array<cor::usize> aarr({ 1,2,3,4,5,6,7 }), carr, marr;
	carr = aarr;
	
	REQUIRE(carr == aarr);
	
	marr = cor::isMovable(aarr);

	REQUIRE(marr == carr);
}

CASE("Array:Capacity") {
	cor::Array<cor::usize> arr;
	arr.pushBack(3);

	REQUIRE(arr.size() == 1);
	REQUIRE(arr.capacity() == 4);
	REQUIRE(arr.back() == 3);
	REQUIRE(arr.back() == arr.front());

	arr.pushBack(4);
	REQUIRE(arr.size() == 2);
	REQUIRE(arr.capacity() == 4);
	REQUIRE(arr.back() == 4);
	REQUIRE(arr.front() == 3);
	arr.pushBack(4);
	arr.pushBack(4);
	arr.pushBack(4);
	REQUIRE(arr.capacity() == 16);

	arr.reserve(20);
	REQUIRE(arr.size() == 5);
	REQUIRE(arr.capacity() == 20);
	REQUIRE(arr.back() == 4);
	REQUIRE(arr.front() == 3);
}

CASE("Array:benchmarkcomp") {
	std::vector<int> vec;
	cor::Array<int> arr;
	int count = 10000;

}

