#include"main.hpp"
#include"headers.hpp"

namespace measuringTime 
{
	using namespace std::chrono_literals; // lets me use 2s or string literals 
	template<typename Time,typename Clock=std::chrono::high_resolution_clock>
	struct perf_timer
	{   
		template <typename F, typename... Args>
		static Time duration(F&& func, Args... args)
		{
			auto start = Clock::now();
			std::invoke(std::forward<F>(func), std::forward<Args>(args)...);// invoke and forward refernce
			auto end = Clock::now();
			return std::chrono::duration_cast<Time>(end - start);
		}
	};

	void exampleFunction1()
	{
		std::this_thread::sleep_for(2s);
	}
	void exampleFunction2()
	{
		std::this_thread::sleep_for(1s);
	}
	void measuringTime_main()
	{
		auto t1 = perf_timer<std::chrono::microseconds>::duration(exampleFunction1);
		std::cout << "Example function 1 execution time is :" << t1 << std::endl;
		auto t2 = perf_timer<std::chrono::milliseconds>::duration(exampleFunction2);
		std::cout << "Example function 2 execution time is :" << t2 << std::endl;
	}
}