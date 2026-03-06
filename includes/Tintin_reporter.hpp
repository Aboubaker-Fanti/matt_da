#ifndef TINTIN_REPORTER_HPP
# define TINTIN_REPORTER_HPP

# include <string>
# include <fstream>

# define LOG_DIR  "/var/log/matt_daemon"
# define LOG_FILE "/var/log/matt_daemon/matt_daemon.log"

class Tintin_reporter
{
	public:
		Tintin_reporter();
		Tintin_reporter(const Tintin_reporter& other);
		Tintin_reporter& operator=(const Tintin_reporter& other);
		~Tintin_reporter();

		void	log(const std::string& level, const std::string& message);

	private:
		std::ofstream	_logFile;
		size_t logIndex_ = 5;

		std::string		_getTimestamp() const;
		void			_openLogFile();
};

#endif
