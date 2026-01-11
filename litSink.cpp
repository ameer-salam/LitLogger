#include "litSink.h"
#include <thread>
#include <mutex>
#include <condition_variable>

bool LitSink::litSinkIn(const std::string& message) {
    std::lock_guard<std::mutex> lock(m_sinkMutex);
    m_messageQueue.push(message);
    m_sinkCondition.notify_one();
}

void LitSink::processMessages() {
    while(true){
        std::unique_lock<std::mutex> lock(m_sinkMutex);

        m_sinkCondition.wait(lock, [this]{
            return !m_messageQueue.empty() || m_exit;
        });

        while (!m_messageQueue.empty()){
            std::string message = m_messageQueue.front();
            m_messageQueue.pop();

            if (m_logFileStream.is_open()) {
                m_logFileStream << message << std::endl;
            }

            if(m_exit) break;
        }
    }
}

LitSink& LitSink::getLitSink(const std::string& logFileStream = ""){
    static LitSink instance(logFileStream);
    return instance;
}

LitSink::LitSink(std::ofstream& logFileStream){
    if(logFileStream.is_open()){
        m_logFileStream = logFileStream;
    }
}