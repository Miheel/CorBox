#include "test.hpp"
#include "static_array.hpp"
#include <utility.hpp>

CASE("static_arr:CTORnAccess")
{
	cor::Static_Array<int, 0> defarr;
	REQUIRE(defarr.size() == 0);

	cor::Static_Array<int, 5> defarrsize;
	REQUIRE(defarrsize.size() == 5);

	cor::Static_Array<int, 7> init_arr{ 1,2,3,4,5,6,7 };

	REQUIRE(init_arr.size() == 7);
	REQUIRE(init_arr.front() == 1);
	REQUIRE(init_arr.back() == 7);

	cor::Static_Array copy_arr(init_arr);

	REQUIRE(copy_arr.size() == 7);
	REQUIRE(copy_arr.front() == 1);
	REQUIRE(copy_arr.back() == 7);

	for (size_t i = 0; i < copy_arr.size(); i++)
	{
		REQUIRE(copy_arr[i] == init_arr[i])
	}

	cor::Static_Array move_arr(cor::isMovable(copy_arr));

	REQUIRE(move_arr.size() == 7);
	REQUIRE(move_arr.front() == 1);
	REQUIRE(move_arr.back() == 7);

	for (size_t i = 0; i < move_arr.size(); i++)
	{
		REQUIRE(move_arr[i] == init_arr[i])
	}

	cor::Static_Array copy_ass_arr = init_arr;

	REQUIRE(copy_ass_arr.size() == 7);
	REQUIRE(copy_ass_arr.front() == 1);
	REQUIRE(copy_ass_arr.back() == 7);

	for (size_t i = 0; i < copy_ass_arr.size(); i++)
	{
		REQUIRE(copy_ass_arr[i] == init_arr[i])
	}

	cor::Static_Array move_ass_arr = cor::isMovable(move_arr);

	REQUIRE(move_ass_arr.size() == 7);
	REQUIRE(move_ass_arr.front() == 1);
	REQUIRE(move_ass_arr.back() == 7);

	for (size_t i = 0; i < move_ass_arr.size(); i++)
	{
		REQUIRE(move_ass_arr[i] == init_arr[i])
	}
}

CASE("static_arr:fill")
{
	cor::Static_Array<int, 5> arr;

	arr.fill(3);
	REQUIRE(arr.size() == 5);
	for (auto& e : arr)
	{
		REQUIRE(e == 3);
	}
}
