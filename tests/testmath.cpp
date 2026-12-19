#include "test.hpp"
#include "math.hpp"
#include <array.hpp>
#include <utility.hpp>
#include <types.hpp>

CASE("math:signage") {
	REQUIRE(cor::abs(-100) == 100);
	REQUIRE(cor::abs(100) == 100);

	REQUIRE(cor::sign(-100) == -1);
	REQUIRE(cor::sign(100) == 1);

	REQUIRE(cor::eveness(2) == 1);
	REQUIRE(cor::eveness(3) == -1);
	REQUIRE(cor::eveness(-2) == 1);
	REQUIRE(cor::eveness(-3) == -1);
}

CASE("math:powersnroots") {
	REQUIRE(cor::pow(0, 65436) == 0);
	REQUIRE(cor::pow(432643, 0) == 1);
	REQUIRE(cor::pow(1, 7653) == 1);
	REQUIRE(cor::pow(543243, 1) == 543243);
	REQUIRE(cor::pow(2, 2) == 4);
	REQUIRE(cor::pow(2, 5) == 32);
	REQUIRE(cor::pow(-1, 2) == 1);
	REQUIRE(cor::pow(-1, 3) == -1);
	REQUIRE(cor::pow(4, -1) == 1 / 4);
	REQUIRE(cor::pow(2, -5) == 1 / 32);

	REQUIRE(cor::sqrt(4) == 2);
	REQUIRE(cor::sqrt(25) == 5);

	double std_sqrt = std::sqrt(2);
	double cor_sqtr = cor::sqrt(2);
	REQUIRE(cor::abs(std_sqrt - cor_sqtr) < 1e-6);

	std_sqrt = std::sqrt(200);
	cor_sqtr = cor::sqrt(200);
	REQUIRE(cor::abs(std_sqrt - cor_sqtr) < 1e-6);

	std_sqrt = std::sqrt(3);
	cor_sqtr = cor::sqrt(3);
	REQUIRE(cor::abs(std_sqrt - cor_sqtr) < 1e-6);
}

CASE("math:sums") {
	REQUIRE(cor::sum(1, 2, 3, 4, 5, 6, 7, 8, 9, 10) == 55);
	REQUIRE(cor::product(1, 2, 3, 4, 5, 6, 7, 8, 9, 10) == 3628800);
	REQUIRE(cor::product(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0) == 0);

	cor::Array<int> arr{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	REQUIRE(cor::acumulate(arr.begin(), arr.end()) == 55);
	REQUIRE(cor::acumulate(arr.begin(), arr.end(), cor::Multiply<int>()) == 3628800);
}

CASE("math:factor") {
	REQUIRE(cor::factorization(12) == cor::Array<cor::usize>({ 2, 2, 3 }));
	REQUIRE(cor::factorization(13) == cor::Array<cor::usize>({ 13 }));
	REQUIRE(cor::factorization(35) == cor::Array<cor::usize>({ 5, 7 }));
	REQUIRE(cor::factorization(77) == cor::Array<cor::usize>({ 7, 11 }));
	//primefactorization()
}

CASE("math:phi"){
	REQUIRE(cor::phiFunk(6) == 2);
	REQUIRE(cor::phiFunk(7) == 6);
	REQUIRE(cor::phiFunk(12) == 4);
	REQUIRE(cor::phiFunk(25) == 20);
	REQUIRE(cor::phi(6) == 2);
	REQUIRE(cor::phi(7) == 6);
	REQUIRE(cor::phi(12) == 4);
	REQUIRE(cor::phi(25) == 20);
}

CASE("math:lcmgcd"){
	//lcm_prime()
	REQUIRE(cor::lcm(12, 15) == 60);
	REQUIRE(cor::lcm(579, 403) == 233337);
	REQUIRE(cor::lcm(13, 11) == 143);
	
	REQUIRE(cor::gcd(13, 11) == 1);
	REQUIRE(cor::gcd(579, 403) == 1);
	REQUIRE(cor::gcd(8, 12) == 4);

	auto [gcd1, x1, y1] = cor::egcd(30, 20);
	REQUIRE(gcd1 == 10);
	REQUIRE(x1 == 1);
	REQUIRE(y1 == -1);

	auto [gcd2, x2, y2] = cor::egcd(35, 15);
	REQUIRE(gcd2 == 5);
	REQUIRE(x2 == 1);
	REQUIRE(y2 == -2);
}

CASE("math:factorial") {
	REQUIRE(cor::factorial(0) == 1);
	REQUIRE(cor::factorial(1) == 1);
	REQUIRE(cor::factorial(5) == 120);

	REQUIRE(cor::semifactorial(0) == 1);
	REQUIRE(cor::semifactorial(1) == 1);
	REQUIRE(cor::semifactorial(5) == 15);
	REQUIRE(cor::semifactorial(7) == 105);


	auto aprox = cor::factorialAprox(5);
}

CASE("math:bases") {
	REQUIRE(cor::toDeci("1010", 2) == 10);
	REQUIRE(cor::toDeci("0101", 2) == 5);
	REQUIRE(cor::toDeci("F", 16) == 15);

	REQUIRE(cor::fromDeci(5, 2) == "101");
	REQUIRE(cor::fromDeci(15, 2) == "1111");
	REQUIRE(cor::fromDeci(15, 8) == "17");
	REQUIRE(cor::fromDeci(15, 16) == "F");
	REQUIRE(cor::fromDeci(255, 16) == "FF");

	REQUIRE(cor::baseconvert("0101", 2, 16) == "5");
	REQUIRE(cor::baseconvert("101101001010", 2, 8) == "5512");
	REQUIRE(cor::baseconvert("101101001010", 2, 10) == "2890");
	REQUIRE(cor::baseconvert("101101001010", 2, 16) == "B4A");
}

CASE("math:degrad") {
	REQUIRE(cor::degToRad(360) == cor::TWO_PI);
	REQUIRE(cor::degToRad(180) == cor::PI);
	REQUIRE(cor::degToRad(90) == cor::HALF_PI);
	REQUIRE(cor::radToDeg(cor::HALF_PI) == 90);
	REQUIRE(cor::radToDeg(cor::PI) == 180);
	REQUIRE(cor::radToDeg(cor::TWO_PI) == 360);
	REQUIRE(cor::degToRad(45) == 0.78539816339744828)
}
