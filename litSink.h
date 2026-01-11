#include <iostream>
#include <fstream>
#include <string>
#include <ostream>
#include "litLogger.h"
#include <mutex>
#include <condition_variable>
#include <queue>

class LitSink {
    static bool litSinkIn(const std::string& message);

    LitSink& getLitSink(const std::string& logFileStream = "");

    ~LitSink() {
        m_exit = true;
        m_sinkCondition.notify_all();
        if(m_processingThread.joinable()){
            m_processingThread.join();
        }
    }

private:
    explicit LitSink(std::ofstream& logFileStream);
    void processMessages();

    std::ofstream& m_logFileStream;
    std::mutex m_sinkMutex;
    std::condition_variable m_sinkCondition;
    std::queue<std::string> m_messageQueue;
    std::atomic<bool> m_exit{false}
};