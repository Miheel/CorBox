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
		FunkPtr funk = nullptr;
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
#define UNIQUE_NAME_CONCAT_IMPL(name, counter) name##counter
#define UNIQUE_NAME_CONCAT(name, counter) UNIQUE_NAME_CONCAT_IMPL(name, counter)

#define CASE_IMPL2(name, label, id) static void name();\
					static Test::Registrar UNIQUE_NAME_CONCAT(reg, id)(label , name);\
					static void name()

#define CASE_IMPL(label, id) CASE_IMPL2(UNIQUE_NAME_CONCAT(___TEST_CASE___ , id), label, id)

#define CASE(label) CASE_IMPL(label, __COUNTER__)
					
#define CHECK(cond) do {\
						Test::check((cond), __FILE__, __LINE__, __func__, #cond);\
					}while (false);

#define REQUIRE_IMPL(cond) if(!(cond)){\
						CHECK(cond)\
						return;}

#define REQUIRE(cond) REQUIRE_IMPL(cond)

//#define BENCHMARK_IMPL(label, iterations, id) cor::usize __i__ = 0; for(cor::time::TimeGuard CASE_NAME(TIMER, id)(label);__i__ < iterations;__i__++)
#define BENCHMARK_IMPL2(name, label, _iterations_, _id_, ...)\
for (bool _run_scope_##_id_ = true; _run_scope_##_id_; _run_scope_##_id_ = false) \
	for (cor::time::OwnTimer name; _run_scope_##_id_; std::cout << "Benchmark " \
													  << label << ". Average: " \
													  << name.elapsedaccumulated() / _iterations_ \
													  << '\n', _run_scope_##_id_ = false)\
		for (size_t _i_##_id_ = _iterations_; _i_##_id_ > 0; _i_##_id_--)\
			for (bool _preparation_##_id_ = (__VA_ARGS__ __VA_OPT__(,) true); _preparation_##_id_; _preparation_##_id_ = false)/*if __VA_ARGS__ is not empty __VA_OPT__(content) expands to content else expands to nothing */ \
				for (bool _once_##_id_ = (name.start(), true); _once_##_id_; name.stop(), /*comma operator var x = (a,b,c,d) evaluate from left to right and discard all by the last and asign to var */\
																			 name.lap(), \
																			 (_iterations_ > 1 ? \
																			 std::cout << "	Per lap time: " << name.elapsedTime() << "\n" : std::cout), \
																			 _once_##_id_ = false)

#define BENCHMARK_IMPL(label, _iterations_, _id_, ...) 	BENCHMARK_IMPL2(UNIQUE_NAME_CONCAT(_timer_, _id_), label, _iterations_, _id_, __VA_ARGS__)

#define BENCHMARK(label, _iterations_, ...) BENCHMARK_IMPL(label,_iterations_, __COUNTER__, __VA_ARGS__)
						

#ifdef T_MAIN
int main()
{

	Test::getRegistry().runTests();

	return Test::nrOfReports() == 0 ? 0 : 1;
}

#endif // T_MAIN


#endif // !TEST_HPP
