#pragma once
#include <unordered_set>
#include <string>
#include <pthread.h>

class VisitedSet {
public:
    VisitedSet()  { pthread_mutex_init(&mutex, NULL); }
    ~VisitedSet() { pthread_mutex_destroy(&mutex); }

    bool tryInsert(const std::string& url) {
        pthread_mutex_lock(&mutex);
        bool inserted = visited.insert(url).second;
        pthread_mutex_unlock(&mutex);
        return inserted;
    }
    bool contains(const std::string& url) {
        pthread_mutex_lock(&mutex);
        bool found = visited.count(url) > 0;
        pthread_mutex_unlock(&mutex);
        return found;
    }
    int size() {
        pthread_mutex_lock(&mutex);
        int s = visited.size();
        pthread_mutex_unlock(&mutex);
        return s;
    }

private:
    std::unordered_set<std::string> visited;
    pthread_mutex_t mutex;
};
