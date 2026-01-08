#include <filesystem>
#include <iostream>

#include "litLogger.h"

LitLogger& LitLogger::defaul_LitLogger(){

	//create LitLogger dumpfile
	std::filesystem::path srcPath(__FILE__);
	std::filesystem::path srcDir = srcPath.parent_path();
    	auto logFilePath = srcDir / "litLoggerDump.txt";
	
	static LitLogger litLoggerInstance(logFilePath);	
	return litLoggerInstance;
}

LitLogger::LitLogger(std::filesystem::path logFilePath) : dumpFilePath(logFilePath){
    std::filesystem::create_directory(dumpFilePath);
}