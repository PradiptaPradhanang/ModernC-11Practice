#include"main.hpp"
#include"headers.hpp"

namespace frequentElement
{

	template<typename T>
	using pairVector = std::vector<std::pair<T, size_t>>;
	template<typename T>
	pairVector<T> find_frequent(std::vector<T> const& range)
	{
		std::map<T, size_t> counts;
		for (auto const& e : range)counts[e]++;

		auto maxElements = std::max_element(std::cbegin(counts), std::cend(counts),
			[](auto const& e1, auto const& e2) {return e1.second < e2.second;});
		///first -> original number, second--> frequency
		// gives the maximum frequency
		
		pairVector<T>result;
	std:copy_if(std::begin(counts), std::end(counts), std::back_inserter(result), [maxElements](auto const& elem) {return elem.second == maxElements->second;});
		
		
		return result;
	}

	void frequentElement_main()
	{
		auto range = std::vector<int>{ 1,1,3,5,8,13,3,5 };
		auto result = find_frequent(range);
		for (auto const& e : result)
		{
			std::cout << e.first << ":" << e.second << std::endl;
		}
	}


}