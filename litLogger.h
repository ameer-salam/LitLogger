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

	static LitLogger& defaul_LitLogger(const std::string& litDumpFilePath = "");


	~LitLogger() = default;

private:
	explicit LitLogger(std::string logFilePath);

	std::string getSystemTimeAndDate();

	bool createLogFile(const std::string* logFilePath);

	void setLitVerbose(LitLogger::LitVerbose verboseLevel = LitLogger::LitVerbose::LitInfo);
	
	LitVerbose m_verboseLevel = LitVerbose::LitInfo;
	std::ofstream m_logFileStream;
	std::string m_dumpFilePath;
};