#include <iostream>
#include "litLogger.h"
#include <time.h>
#include <ctime>
#include <fstream>
#include <filesystem>
#include <ctime>
#include <cstdio>

// improvements
/*
1. thread safety
2. passing a different path will be ignored befause of static instance in defaul_LitLogger
3. split initialization and get instance functions
4. minimize the includes
5. use PIMPL
6. implement templates std::format
7. 	include/litLogger.h (Public API)
	src/litLogger.cpp (Implementation)
	examples/ (Show users how to use it)
	CMakeLists.txt (Standard build system for C++)
8. Log roation
9. Console colouring
10. Namespace
*/

// this is a getter function to get the instane of the logger
LitLogger &LitLogger::getLitLoggerInstance()
{
	static LitLogger instance;
	return instance;
}

void LitLogger::litTrace(const std::string &msg)
{
	getLitLoggerInstance().flushMessage((getLitLoggerInstance().getSystemTime() + " [TRACE] : " + msg + "\n"));
}

void LitLogger::litInfo(const std::string &msg)
{
	getLitLoggerInstance().flushMessage((getLitLoggerInstance().getSystemTime() + " [INFO] : " + msg + "\n"));
}

void LitLogger::litMessage(const std::string &msg)
{
	getLitLoggerInstance().flushMessage((getLitLoggerInstance().getSystemTime() + " [MESSAGE] : " + msg + "\n"));
}

void LitLogger::litDebug(const std::string &msg)
{
	getLitLoggerInstance().flushMessage((getLitLoggerInstance().getSystemTime() + " [DEBUG] : " + msg + "\n"));
}

void LitLogger::litCritical(const std::string &msg)
{
	getLitLoggerInstance().flushMessage((getLitLoggerInstance().getSystemTime() + " [CRITICAL] : " + msg + "\n"));
}

void LitLogger::litFatal(const std::string &msg)
{
	getLitLoggerInstance().flushMessage((getLitLoggerInstance().getSystemTime() + " [FATAL] : " + msg + "\n"));
}

std::string LitLogger::getSystemTime()
{
	std::string systemTime = "";
	time_t sysTime = time(NULL);
	tm sysTimeStruct;
	localtime_r(&sysTime, &sysTimeStruct);
	char buffer[72];

	std::snprintf(
		buffer,
		sizeof(buffer),
		"%02d:%02d:%02d_%02d:%02d:%04d",
		sysTimeStruct.tm_hour,
		sysTimeStruct.tm_min,
		sysTimeStruct.tm_sec,
		sysTimeStruct.tm_mday,
		sysTimeStruct.tm_mon + 1,
		sysTimeStruct.tm_year + 1900);
	return buffer;
}

void LitLogger::flushMessage(const std::string &msg)
{
	if (m_sinkFileOpen)
    {
        m_logFileStream << msg;
        m_logFileStream.flush();
    }
}

LitLogger::LitLogger()
{
	initializeLogger();
}

void LitLogger::initializeLogger()
{
	std::string timeAtCreation = getTimeAndDate();

    std::filesystem::path logPath =
        std::filesystem::current_path()
        / ("litLoggerDump_" + timeAtCreation + ".txt");

    m_logDumpFilePath = logPath.string();

    initializeSink(m_logDumpFilePath);
}

void LitLogger::initializeSink(const std::string &dumpFilePath)
{
	m_logFileStream.open(
        dumpFilePath,
        std::ios::out | std::ios::app
    );

    if (m_logFileStream.is_open())
    {
        m_sinkFileOpen = true;
    }
    else
    {
        std::cerr << "Failed to open log file: " << dumpFilePath << '\n';
    }
}

void LitLogger::setLitVerbose(LitVerbose verboseLevel)
{
	if (m_verboseLevel != verboseLevel)
	{
		m_verboseLevel = verboseLevel;
	}
	return;
}

std::string LitLogger::getTimeAndDate()
{
	std::time_t currentEpochTime = std::time(nullptr);
	std::tm currentLocalTime;
	localtime_r(&currentEpochTime, &currentLocalTime);

	auto timeFormat = [](int v)
	{
		return (v < 10 ? "0" : "") + std::to_string(v);
	};

	std::string timeAndDate =
		timeFormat(currentLocalTime.tm_hour) + "." +
		timeFormat(currentLocalTime.tm_min) + "." +
		timeFormat(currentLocalTime.tm_sec) + "_";

	return timeAndDate;
}