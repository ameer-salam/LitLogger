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