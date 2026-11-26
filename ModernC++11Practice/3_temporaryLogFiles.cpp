#include"headers.hpp"
#include"main.hpp"
namespace temporaryLogFiles
{
	namespace fs = std::filesystem;

	class logger
	{
		fs::path logPath;
		std::ofstream logFile;

	public:
		logger()
		{
			auto name = rand();
			logPath = R"(D:\)" / fs::path(std::to_string(name) + ".tmp"); // divison operator overloading
			logFile.open(logPath.c_str(), std::ios::out | std::ios::trunc);
		}
		~logger()noexcept // promise that the exception wont be thrown in destructor
		{
			try 
			{
				if (logFile.is_open())
					logFile.close();
			}
			catch (...)
			{ }
		}
		void persist(fs::path const& path)
		{
			logFile.close();
			fs::rename(logPath, R"(D:\)"/ path);
			logPath.clear();
		}
		logger &operator<<(std::string_view message)// log.operator<<
		{
			logFile << message.data() << '\n';
			return *this;
		}

	};


	void temporaryLogFiles_main()
	{
		logger log;
		try
		{
			log << "this is a line " << "and this is another one";//log.operator<<("Hello").operator<<("World");
			throw std::runtime_error("error");
		}
		catch (...)
		{
			log.persist(R"(log.txt)");// raw string literals
		}
	}
}
