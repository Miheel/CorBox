#include "test.hpp"
#include "type_traits.hpp"

CASE("type traits:remove") {
	REQUIRE((cor::IsSame_v<cor::RemoveReference_T<int>, int> == true));
	REQUIRE((cor::IsSame_v<cor::RemoveReference_T<int&>, int> == true));
	REQUIRE((cor::IsSame_v<cor::RemoveReference_T<int&&>, int> == true));


	REQUIRE((cor::IsSame_v<cor::RemoveExtent_T<int>, int> == true));
	REQUIRE((cor::IsSame_v<cor::RemoveExtent_T<int[]>, int> == true));
	REQUIRE((cor::IsSame_v<cor::RemoveExtent_T<int[4]>, int> == true));

	REQUIRE((cor::IsSame_v<cor::RemoveConst_T<int>, int> == true));
	REQUIRE((cor::IsSame_v<cor::RemoveConst_T<const int>, int> == true));
}

CASE("type traits:is") {
	REQUIRE(cor::TrueType::value == true);
	REQUIRE(cor::FalseType::value == false);

	REQUIRE((cor::IsSame_v<int, int> == true));
	REQUIRE((cor::IsSame_v<int, float> == false));

	REQUIRE(cor::IsIntegral_v<bool> == true);
	REQUIRE(cor::IsIntegral_v<const bool> == true);
	REQUIRE(cor::IsIntegral_v<char> == true);
	REQUIRE(cor::IsIntegral_v<char>);
	REQUIRE(cor::IsIntegral_v<signed char>);
	REQUIRE(cor::IsIntegral_v<unsigned char>);

	REQUIRE(cor::IsIntegral_v<float> == false);
	REQUIRE(cor::IsIntegral_v<const int>);

	REQUIRE(cor::IsFloating_v<float> == true);
	REQUIRE(cor::IsFloating_v<int> == false);

	int arr[3];
	int* ptrarr[3];
	int arrnos[] = { 1,2,3,4 };

	REQUIRE(cor::IsArray_T<int> == false);
	REQUIRE(cor::IsArray_T<int[]> == true);
	REQUIRE(cor::IsArray_T<decltype(arr)> == true);
	REQUIRE(cor::IsArray_T<decltype(ptrarr)> == true);
	REQUIRE(cor::IsArray_T<decltype(arrnos)> == true);
	
	
	int* iptr = nullptr;
	const int* ciptr = nullptr;
	int* const iptrc = nullptr;
	
	REQUIRE(cor::IsPtr_V<decltype(arr)> == false);
	REQUIRE(cor::IsPtr_V<decltype(ptrarr)> == false);
	REQUIRE(cor::IsPtr_V<decltype(iptr)> == true);
	REQUIRE(cor::IsPtr_V<decltype(ciptr)> == true);
	REQUIRE(cor::IsPtr_V<decltype(iptrc)> == true);

	int i = 2;
	REQUIRE((cor::IsPresent_v<int, decltype(arr), decltype(iptr), decltype(i)> == true))
	REQUIRE((cor::IsPresent_v<float, decltype(arr), decltype(iptr), decltype(i)> == false))
}

CASE("type traits:typeindex") {

	//find index of type in type pack
	REQUIRE((cor::index_of_v<int, int, bool, float, char> == 0));
	REQUIRE((cor::index_of_v<int, bool, float, int, char> == 2));

	//get type at index in type pack
	REQUIRE((cor::IsSame_v<cor::TypeAt_t<0, int, bool, float, int, char>, int> == true));
	REQUIRE((cor::IsSame_v<cor::TypeAt_t<2, int, bool, float, int, char>, float> == true));
	REQUIRE((cor::IsSame_v<cor::TypeAt_t<4, int, bool, float, int, char>, char> == true));
	REQUIRE((cor::IsSame_v<cor::TypeAt_t<3, int, bool, float, int, char>, char> == false));
}
