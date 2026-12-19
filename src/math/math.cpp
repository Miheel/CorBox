#include "assert.hpp"
#include "math.hpp"
#include <algorithms.hpp>
#include <array.hpp>
#include <cmath>
#include <cstdlib>
#include <map>
#include <string.hpp>
#include <tuple>
#include <types.hpp>
#include <utility.hpp>

int cor::eveness(cor::i64 num)
{
	return num % 2 == 0 ? 1 : -1;
}

double cor::sqrt(double num)
{
	assert(cor::sign(num) == 1);
	double estimate = num / 2, newestimate = 0;
	while (true)
	{
		newestimate = 0.5 * (estimate + (num / estimate));
		if (std::abs(estimate - newestimate) < 1e-12)
		{
			break;
		}
		estimate = newestimate;
	}
	return estimate;
}

cor::Array<cor::usize> cor::factorization(cor::usize n)
{
	cor::Array<cor::usize> factor_list;
	cor::usize p = static_cast<cor::usize>(std::sqrt(n));

	for (cor::usize i = 2; i <= p; i++)
	{
		while (n % i == 0)
		{
			factor_list.pushBack(i);
			n = n / i;
		}
	}
	if (n > 1)
	{
		factor_list.pushBack(n);
	}
	return factor_list;
}

std::map<cor::usize, cor::usize> cor::primefactorization(cor::usize n)
{
	std::map<cor::usize, cor::usize> pFacMap;
	while (n % 2 == 0)
	{
		if (pFacMap.find(2) != pFacMap.end())
		{
			pFacMap[2]++;
		}
		else
		{
			pFacMap.insert({ 2, 1 });
		}
		n = n / 2;
	}

	for (cor::usize i = 3; i <= static_cast<cor::usize>(cor::sqrt(n)); i++)
	{
		while (n % i == 0)
		{
			if (pFacMap.find(i) != pFacMap.end())
			{
				pFacMap[i]++;
			}
			else
			{
				pFacMap.insert({ i, 1 });
			}
			n = n / i;
		}
	}

	if (n > 2)
	{
		if (pFacMap.find(n) != pFacMap.end())
		{
			pFacMap[n]++;
		}
		else
		{
			pFacMap.insert({ n, 1 });
		}
	}
	return pFacMap;
}

cor::usize cor::phiFunk(usize n)
{
	auto factors = primefactorization(n);
	cor::usize product = 1;
	for (auto& e : factors)
	{
		product *= cor::pow(e.first, e.second - 1) * (e.first - 1);
	}

	return product;
}

cor::usize cor::phi(usize n)
{
	auto product = n;

	for (size_t i = 2; i * i <= n; i++)
	{
		// for each prime up to sqrt of n
		// if i is a factor of n
		if (n % i == 0)
		{
			// remove all multiples of the same factor
			while (n % i == 0)
			{
				n = n / i;
			}
			// EX Prime factors of n = 30: 2, 3, 5
			// So the formula gives :
			//  𝜙(30) = 30 * (1-1/2) * (1-1/3) * (1-1/5) =
			//  30 * (2/2-1/2) * (3/3-1/3) * (5/5-1/5) =
			//  30 * 1/2 * 2/3 * 4/5 =
			//  30/2 * 2/3 * 4/5 = 15 * 2/3 * 4/5 =
			//  30/3 * 4/5 = 10 * 4/5 =
			//  40 / 5 = 8

			// product * (1 - 1 / p)
			product = product - product / i;
		}
	}
	// if theres anything left in n it must be a prime factor
	// so aply the same logic one more time for that factor
	if (n > 1)
	{
		product = product - product / n;
	}
	return product;
}

cor::usize cor::lcm(int n1, int n2)
{
	return cor::abs(static_cast<long long>(n1) * n2) / cor::gcd(n1, n2);
}

cor::usize cor::gcd(int n1, int n2)
{
	if (n1 < n2)
	{
		cor::swap(n1, n2);
	}
	while (n2 > 0)
	{
		auto r = n1 % n2;
		n1 = n2;
		n2 = r;
	}
	return n1;
}

std::tuple<int, int, int> cor::egcd(int n1, int n2)
{
	auto a = n1, b = n2;
	auto s0 = 1, t0 = 0; // Coefficients for a: a = a0 * s0 + b0 * t0
	auto s1 = 0, t1 = 1; // Coefficients for b: b = a0 * s1 + b0 * t1

	while (b > 0)
	{
		int q = a / b, r = a - b * q;
		// Derivation:
		// r = a - b * q
		// r = (a * s0 + b * t0) - q * (a * s1 + b * t1)
		// r = a * s0 + b * t0 - q * a * s1 - q * b * t1
		// r = (s0 - q * s1) * a + (t0 - q * t1) * b

		a = b;
		b = r;
		int s = s0 - q * s1;
		int t = t0 - q * t1;

		/*Coefficients new a*/ s0 = s1, t0 = t1;
		/*Coefficients new b "r" */ s1 = s;
		t1 = t;
	}
	// a is gcd(n1,n2)
	// Bézout coefficients: s0 and t0. so that n1 * s0 + n2 * t0 = a
	return { a, s0, t0 };
}

cor::usize cor::factorial(cor::usize n)
{
	cor::usize product = 1;
	if (n == 0 || n == 1)
	{
		return product;
	}
	for (cor::usize i = 1; i <= n; i++)
	{
		product *= i;
	}

	return product;
}

cor::usize cor::semifactorial(cor::usize n)
{
	cor::usize product = 1;
	if (n == 0 || n == 1)
	{
		return product;
	}
	for (cor::usize i = n; i >= 2; i -= 2)
	{
		product *= i;
	}
	return product;
}

cor::usize cor::factorialAprox(cor::usize n)
{
	double aprox = std::sqrt(2 * cor::PI * n) * std::pow((n / cor::e), n);
	double corectFactor = 1.0 + (1.0 / (12 * n));
	return static_cast<cor::usize>(aprox * corectFactor);
}

int cor::toDeci(cor::String nr, cor::usize from_b)
{
	size_t j = nr.size() - 1;
	int sum_d = 0;
	for (size_t i = 0; i < nr.size(); i++, j--)
	{
		sum_d += cor::alphatoint(nr[i]) * static_cast<int>(std::pow(from_b, j));
	}
	return sum_d;
}

cor::String cor::fromDeci(int nr, cor::usize to_b)
{
	cor::String newNr;
	int a = nr;
	cor::usize b = to_b;
	while (a > 0)
	{
		int q = a / static_cast<int>(b);
		int r = a % b;
		auto chr = cor::inttoalpha(r);
		newNr.insert(0, 1, chr);
		a = q;
	}
	return newNr;
}

cor::String cor::baseconvert(cor::String nr, cor::usize from_b, cor::usize to_b)
{
	auto deci = toDeci(nr, from_b);
	auto newbase = fromDeci(deci, to_b);
	return newbase;
}

double cor::degToRad(double degrees)
{
	return degrees * (cor::PI / 180.0);
}

double cor::radToDeg(double radians)
{
	return radians * (180.0 / cor::PI);
}
