#ifndef TEST_HPP
#define TEST_HPP

#include "array.hpp"
#include <string>
#include <iostream>
#include "types.hpp"
#include "timer.hpp"

namespace Test
{
	void check(bool cold, const char* file, unsigned int line, const char* func, const char* expr);
	void failReport();

	struct Report
	{
		const char* file;
		unsigned int line;
		const char* func;
		const char* expr;
	};
	std::string to_string(const Report &report);
	static cor::Array<Report> reports;

	cor::usize nrOfReports();

	using FunkPtr = void(*)();
	struct Test_Case
	{
		std::string name;
		FunkPtr funk;
	};

	struct Registry
	{
		void addTest(Test_Case t_case) 
		{
			cases.pushBack(t_case);
		}
		void runTests()
		{
			for (const auto& test : cases)
			{
				std::cout << "running: " << test.name << "\n";
				test.funk();
			}

			Test::failReport();
		}

		cor::Array<Test_Case> cases;
	};

	Registry& getRegistry();


	struct Registrar
	{
		Registrar(const char* name, FunkPtr func) {
			getRegistry().addTest({ name, func });
		}
	};

}
constexpr auto ___TEST_CASE___ = "TEST_CASE";
//need double expansion some line can expand before it's tokenconcatinated with ##
#define CASE_NAME_IMPL(name, counter) name##counter
#define CASE_NAME(name, counter) CASE_NAME_IMPL(name, counter)

#define CASE_IMPL2(name, label, id) static void name();\
					static Test::Registrar CASE_NAME(reg, id)(label , name);\
					static void name()

#define CASE_IMPL(label, id) CASE_IMPL2(CASE_NAME(___TEST_CASE___ , id), label, id)

#define CASE(label) CASE_IMPL(label, __COUNTER__)
					
#define CHECK(cond) do {\
						Test::check((cond), __FILE__, __LINE__, __func__, #cond);\
					}while (false);

#define REQUIRE_IMPL(cond) if(!(cond)){\
						CHECK(cond)\
						return;}

#define REQUIRE(cond) REQUIRE_IMPL(cond)

#define BENCHMARK_IMPL(label, iterations, id) cor::usize __i__ = 0; for(cor::time::TimeGuard CASE_NAME(TIMER, id)(label);__i__ < iterations;__i__++)

#define BENCHMARK(label, iterations) BENCHMARK_IMPL(label,iterations, __COUNTER__) 
						

#ifdef T_MAIN
int main()
{

	Test::getRegistry().runTests();

	return Test::nrOfReports() == 0 ? 0 : 1;
}

#endif // T_MAIN


#endif // !TEST_HPP
