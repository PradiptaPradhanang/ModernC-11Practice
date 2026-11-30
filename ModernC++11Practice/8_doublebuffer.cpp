#include"headers.hpp"
#include"main.hpp"

namespace doubleBuffer
{
	template<typename T>
	class double_buffer
	{
	private:
		std::vector<T> readbuffer;
		std::vector<T> writebuffer;
		mutable std::mutex mt;
		using lockedMutex = std::unique_lock<std::mutex>;
	public:
		explicit double_buffer(size_t const size) :readbuffer(size), writebuffer(size) {}// quite deep reasoning why explicit is used here
		 //mainly to prevent implicit conversion it seems
		 size_t size()const noexcept { return readbuffer.size(); }
		 void write(T const* const ptr, size_t const size)
		 {
			 lockedMutex lock(mt);
			 auto length = std::min(size, writebuffer.size());
			 std::copy(ptr, ptr + length, std::begin(writebuffer));
			 writebuffer.swap(readbuffer);
		 }
		 template<class Output>
		 void read(Output it)const
		 {
			 lockedMutex lock(mt);
			 std::copy(std::cbegin(readbuffer), std::end(readbuffer), it);
		 }

		 T* data()const
		 {
			 lockedMutex lock(mt);
			 return readbuffer.data();//first contiguous array in memory
		 }
		 //T& operator[](size_t const &pos)
		 //{
			// lockedMutex lock(mt);
			// return readbuffer[pos];
		 //}
		 //T const& operator[](size_t const& pos) const // for function overloading only
		 //{
			// lockedMutex lock(mt);
			// return readbuffer[pos];
		 //}
		void swap(double_buffer other)
		{
			std:: swap(readbuffer, other.readbuffer);
			std:: swap(writebuffer, other.writebuffer);
		}
		

	};


	template<typename T>
	void print_buffer(double_buffer <T> const& buf)
	{
		buf.read(std::ostream_iterator<T>(std::cout, " "));
		std::cout << std::endl;
    }


	void doubleBuffer_main()
	{
		double_buffer<int> buf{ 10 };

		std::thread t([&buf]() {
			for (int i = 1;i < 1000;i += 10)
			{
				int data[] = { i,i + 2,i + 1,i + 3,i + 4 };
				buf.write(data, 5);
				using namespace std::chrono_literals;
				std::this_thread::sleep_for(100ms);// chronoliterals facilited the literal strings
			}
			});
		auto start = std::chrono::system_clock::now();
		do {
			print_buffer(buf);
			using namespace std::chrono_literals;
			std::this_thread::sleep_for(150ms);
		} while (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - start).count() < 12);
		t.join();
	}
}