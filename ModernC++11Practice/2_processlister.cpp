#include"headers.hpp"
#include"main.hpp"

namespace processListener
{
#pragma region Declaration
	typedef enum procstatus
	{
		Suspended,
		Running
	};
	typedef enum platforms
	{
		Platform32bit,
		Platform64bit
	};
	struct procinfo
	{
		int id;
		std::string name;
		std::string account;
		size_t memory;
		platforms platform;
		procstatus status;

	};
#pragma endregion

#pragma region HelperFunction
	std::string status_string(procstatus const status)
	{
		if (status == Suspended) return "Suspended";
		else return "Running";
	}

	std::string platform_string(platforms const platform)
	{
		if (platform == Platform32bit)return "32-bit";
		else return "64-bit";
	}
#pragma endregion


	void print_processes(std::vector<procinfo>& processes)
	{
		std::sort(std::begin(processes), std::end(processes),
			[](procinfo const& p1, procinfo const& p2) {
				return p1.name < p2.name; // lambda function with no receiver
			});

		for (auto const& pi : processes)    // using alias in for loop to prevent invoking of copy constructor
		{
			std::cout << std::left << std::setw(25) << std::setfill(' ') << pi.name;
			std::cout << std::left << std::setw(8) << std::setfill(' ') << pi.id;
			std::cout << std::left << std::setw(15) << std::setfill(' ') << pi.account;
			std::cout << std::left << std::setw(10) << std::setfill(' ') << (int)(pi.memory / 1024);
			std::cout << std::left << ' ' << platform_string(pi.platform);
			std::cout << std::left << std::setw(12) << std::setfill(' ') << status_string(pi.status);
			std::cout << std::endl;
		}
	}
	void processlister_main()
	{
		using namespace std::string_literals; // for ""s 
		std::vector<procinfo>processes
		{
			{ 512,"cmd.exe"s,"SYSTEM"s,148293,Platform64bit,Running },
			{ 1044,"chrome.exe"s,"vanilla"s,2518045,Platform32bit,Running },
			{ 10100,"chrome.exe"s,"vanilla"s,2518045,Platform32bit,Suspended },
		};
		print_processes(processes);
	}
}