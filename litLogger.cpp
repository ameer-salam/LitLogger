#include <iostream>
#include "litLogger.h"
#include <time.h>
#include <ctime>
#include <fstream>


//improvements 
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

LitLogger::LitLogger(std::string logFilePath){
	std::string time = this->getSystemTimeAndDate();
	std::string litLogFileName = "litLoggerDump_" + time + ".txt";;
	std::string litLogFilePath;

	if(logFilePath == ""){
		m_dumpFilePath = __FILE__;
		std::string sourcePath = m_dumpFilePath.substr(0, m_dumpFilePath.find_last_of("\\/"));
		logFilePath = sourcePath + "\\" + litLogFileName;
	}
	else{
		logFilePath = logFilePath + "\\" + litLogFileName;
	}

	bool fileCreated = this->createLogFile(&logFilePath);
	if(!fileCreated){
		std::cout << "failed to create a dump file at : " << logFilePath << std::endl;
	}
}

void LitLogger::setLitVerbose(LitVerbose verboseLevel){
	if(m_verboseLevel != verboseLevel){
		m_verboseLevel = verboseLevel;
		std::cout << "LitLogger::Verbosity Changed to " << (int)m_verboseLevel;
	}
	return;
}

LitLogger& LitLogger::defaul_LitLogger(const std::string& litDumpFilePath){
	static LitLogger instance(litDumpFilePath);
	return instance;
}	

int main(){
	LitLogger& logger = LitLogger::defaul_LitLogger("C:\\Users\\ameer\\OneDrive\\Documents\\ameerProjects");
	return 0;
}


std::string LitLogger::getSystemTimeAndDate(){
	std::time_t currentEpochTime = time(nullptr);
	std::tm* currentLocalTime = localtime(&currentEpochTime);
	std::string timeAndDate = std::to_string(currentLocalTime->tm_hour) + "." + std::to_string(currentLocalTime->tm_min) + "." + std::to_string(currentLocalTime->tm_sec) + "_" +
		std::to_string(currentLocalTime->tm_mday) + "-" + std::to_string(currentLocalTime->tm_mon + 1) + "-" + std::to_string(currentLocalTime->tm_year + 1900);
	std::cout << "Current System time returned : " << timeAndDate << std::endl;
	return timeAndDate;
}

bool LitLogger::createLogFile(const std::string* logFilePath){
	m_logFileStream = std::ofstream();
	m_logFileStream.open(*logFilePath, std::ios::out);
	if(m_logFileStream.is_open()){
		std::cout << "Log file created successfully at: " << *logFilePath << std::endl;
	}
	else{
		return false;
	}
	return true;
}