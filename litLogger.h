#include <iostream>
#include <string>
#include <filesystem>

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

	static LitLogger& defaul_LitLogger();

	~LitLogger() = default;

	//methods for logger configuration
	//pass file path as a string and verbose value of type LitVerbose
	bool configureLitLogger();

private:
	explicit LitLogger(std::filesystem::path litLoggerFilePath);

	const std::string dumpFilePath;
};