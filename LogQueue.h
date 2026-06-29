#pragma once
#include <queue>
#include <string>
#include <vector>
#include <pthread.h>

struct LogMessage {
    int threadId;
    std::string text;
};

class LogQueue {
public:
    LogQueue()  { pthread_mutex_init(&mutex, NULL); }
    ~LogQueue() { pthread_mutex_destroy(&mutex); }

    void push(int threadId, const std::string& text) {
        pthread_mutex_lock(&mutex);
        if (messages.size() >= 200) messages.pop();
        messages.push({threadId, text});
        pthread_mutex_unlock(&mutex);
    }

    std::vector<LogMessage> drain() {
        pthread_mutex_lock(&mutex);
        std::vector<LogMessage> out;
        while (!messages.empty()) {
            out.push_back(messages.front());
            messages.pop();
        }
        pthread_mutex_unlock(&mutex);
        return out;
    }

private:
    std::queue<LogMessage> messages;
    pthread_mutex_t mutex;
};
