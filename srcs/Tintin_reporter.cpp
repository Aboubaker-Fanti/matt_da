#include "Tintin_reporter.hpp"
#include <sys/stat.h>
#include <ctime>
#include <iostream>


Tintin_reporter::Tintin_reporter()
{
	logIndex_ = 5;
	_openLogFile();
}

Tintin_reporter::Tintin_reporter(const Tintin_reporter& other)
{
	logIndex_ = 5;
	(void)other;
	_openLogFile();
}

Tintin_reporter& Tintin_reporter::operator=(const Tintin_reporter& other)
{
	(void)other;
	if (this != &other)
	{
		if (_logFile.is_open())
			_logFile.close();
		_openLogFile();
	}
	return *this;
}

Tintin_reporter::~Tintin_reporter()
{
	if (_logFile.is_open())
		_logFile.close();
}

void	Tintin_reporter::_openLogFile()
{
    mkdir(LOG_DIR, 0755);

    std::ifstream in(LOG_FILE);
    size_t lines = 0;
    std::string tmp;
    while (std::getline(in, tmp))
        ++lines;
    logIndex_ = lines;

    _logFile.open(LOG_FILE, std::ios::app);
    if (!_logFile.is_open())
        std::cerr << "Error: could not open log file: " << LOG_FILE << std::endl;
}

std::string	Tintin_reporter::_getTimestamp() const
{
	time_t		now = time(NULL);
	struct tm	*timeinfo = localtime(&now);
	char		buffer[20];

	strftime(buffer, sizeof(buffer), "%d/%m/%Y-%H:%M:%S", timeinfo);
	return std::string(buffer);
}

void	Tintin_reporter::log(const std::string& level, const std::string& message)
{
    ++logIndex_;
    if (!_logFile.is_open())
        return;

    _logFile << "[" << _getTimestamp() << "]"
             << " [ " << level << " ]"
             << " - Matt_daemon: " << message
             << std::endl;
    _logFile.flush();

    if (logIndex_ >= 50) {
        _logFile.close();

        std::string rotated;
        for (int i = 1; i <= 1000; ++i) {
            rotated = std::string(LOG_FILE) + "." + std::to_string(i);
            std::ifstream f(rotated.c_str());
            if (!f.is_open()) {
                break;
            }
        }

        if (std::rename(LOG_FILE, rotated.c_str()) != 0) {
            std::cerr << "Warning: failed to rotate log file to " << rotated << std::endl;
        }

        _logFile.open(LOG_FILE, std::ios::trunc);
        if (!_logFile.is_open())
            std::cerr << "Error: could not reopen log file: " << LOG_FILE << std::endl;
        logIndex_ = 0;
    }
}
