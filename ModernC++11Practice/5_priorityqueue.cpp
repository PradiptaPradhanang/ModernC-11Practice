#include"headers.hpp"
#include"main.hpp"


namespace priorityQueue
{
	template<typename T,
		class Compare = std::less<typename std::vector<T>::value_type>> // std::less<T> ?? 
		class priority_queue
	{
		typedef std::vector<T>::value_type value_type;
		typedef std::vector<T>::size_type size_type;
		typedef std::vector<T>::reference reference;
		typedef std::vector<T>::const_reference const_reference;
	private:
		std::vector<int> data;
		Compare comparer;
	public:
		bool empty() const
		{
			return data.empty();
		}
		size_type size()
		{
			return data.size();
		}
		void push(value_type const& value)
		{
			data.push_back(value); // stores the data
			std::push_heap(std::begin(data), std::end(data), comparer);
		}
		void pop()
		{
			std::pop_heap(std::begin(data), std::end(data), comparer); // smallest element at the front
			data.pop_back();
		}
		const_reference top()const { return data.front(); }
		/*void swap(priority_queue& other)noexcept
		{
			swap(data, other.data);
			swap(comparer, other.comparer);
		}*/
	};
	/*template<class T, class Compare>
	void swap(priority_queue <T, Compare>& lhs, priority_queue<T, Compare>& rhs)
		noexcept(noexcept(lhs.swap (rhs)))///using two noexcept quite an intriguing thing
	{
		lhs.swap(rhs);
	}*/


	void priorityQueue_main()
	{
		priority_queue<int>q;
		//int entry[] = { 1,5,3,1,13,21,8,0 };
		int entry[] = { 50, 30, 40, 10, 20, 35 };
		for (int& i : entry)
		{
			q.push(i);
		}
	
		while (!q.empty())
		{
			std::cout << q.top() <<' ';
			q.pop();
		}

	}
}