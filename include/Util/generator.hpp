#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include <random>
#include <climits>

namespace cor
{

	class Random
	{
	public:
		Random(unsigned seed = std::random_device{}())
			: gen(seed), dist(INT_MIN, INT_MAX)
		{
		}
		Random(int min, int max, unsigned seed = std::random_device{}())
			: gen(seed), dist(min, max)
		{
		}
		int operator()()
		{
			return dist(gen);
		}

	private:
		std::mt19937 gen;
		std::uniform_int_distribution<int> dist;
	};

	class Growing
	{
	public:
		Growing(unsigned seed = std::random_device{}())
			: gen(seed), dist(0, 10), value(dist(gen))
		{
		}
		int operator()()
		{
			value = value + dist(gen);
			return value;
		}

	private:
		std::mt19937 gen;
		std::uniform_int_distribution<int> dist;
		unsigned value;
	};

	class Falling
	{
	public:
		Falling(unsigned seed = std::random_device{}())
			: gen(seed), dist(0, 10), value(dist(gen))
		{
		}
		int operator()()
		{
			value = value - dist(gen);
			return value;
		}

	private:
		std::mt19937 gen;
		std::uniform_int_distribution<int> dist;
		unsigned value;
	};

	class Constant
	{
	public:
		Constant(unsigned seed = std::random_device{}())
			: val(seed)
		{
		}
		int operator()()
		{
			return val;
		}

	private:
		unsigned val;
	};

}

#endif // !GENERATOR_HPP
