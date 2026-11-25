///abundant numbers
// what is an abundant number? 
// For eg: the number 12 has 5 proper divisors i.e. 1,2,3,4 and 6. Their sum is 16.
// whiuch makes 12 an abundant number.Meaning its a number for which the sum of its proper divisors is greater than the nubmer itself
#include"headers.hpp"
using namespace std;
namespace abundantNumber
{
	int sum_proper_divisors(int const number)
	{
		int result = 1;
		for (int i = 2;i <= sqrt(number);i++)
		{  // it seems that every pair has at least one factor at or below $\sqrt{\text{number}}$.
			if (number % i == 0)
			{
				result += (i == (number / i)) ? i : (i + number / i);
			}
		}
		return result;
	}
	void print_abundant(int const limit)
	{
		for (int number = 12;number <= limit;++number)
		{
			auto sum = sum_proper_divisors(number);
			if (sum > number)
			{
				cout << number << "is ana abundant number" << endl;
				cout << number << ":abundance is " << sum - number << endl;
			}
		}
	}

	void main_abundant_numbers()
	{
		int limit = 0;
		cout << "Please Enter Upper Limit:";
		cin >> limit;
		print_abundant(limit);
	}
}