#pragma once
#include <queue>
#include <string>
#include <pthread.h>

struct URLItem {
    std::string url;
    int depth;
};

class URLQueue {
public:
    URLQueue();
    ~URLQueue();

    void push(const std::string& url, int depth);
    bool pop(URLItem& item);
    bool isEmpty();
    int size();

private:
    std::queue<URLItem> queue;
    pthread_mutex_t mutex;
};
