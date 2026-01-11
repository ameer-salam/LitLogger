#pragma once
#include <iostream>
#include <string>
#include <fstream>

class LitLogger{

public:
	enum class LitVerbose {
		LitTrace = 0,
		LitDebug,
		LitInfo,
		LitMessage,
		LitCritical,
		LitFatal
	};

	//for Windows systems, if the file path you provide is an empty string,
	//the log file will be created in the same directory as the source file.
	
	//for custom file path, provide the directory path only, the logger will create the log file inside that directory.
	//example: "C:\Users\ameer\OneDrive\Documents\ameerProjects" -> pass the argument as
	// "C:\\Users\\ameer\\OneDrive\\Documents\\ameerProjects"
	static LitLogger& getLitLoggerInstance();

	static void litTrace(const std::string &msg);
	static void litDebug(const std::string &msg);
	static void litInfo(const std::string &msg);
	static void litMessage(const std::string &msg);
	static void litCritical(const std::string &msg);
	static void litFatal(const std::string &msg);

	~LitLogger() = default;

private:
	explicit LitLogger();
	void initializeLogger();
	void initializeSink(const std::string& dumpFilePath);
	void flushMessage(const std::string& msg);

	std::string getTimeAndDate();
	std::string getSystemTime();

	bool createLogFile(const std::string* logFilePath);

	void setLitVerbose(LitLogger::LitVerbose verboseLevel = LitLogger::LitVerbose::LitInfo);
	time_t m_timeAtInstanceCreation;

	LitVerbose m_verboseLevel = LitVerbose::LitInfo;
	std::ofstream m_logFileStream;
	std::string m_logDumpFilePath;
	bool m_sinkFileOpen = false;
};
