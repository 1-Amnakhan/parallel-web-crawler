#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include <pthread.h>

class KeywordIndex {
public:
    KeywordIndex()  { pthread_mutex_init(&mutex, NULL); }
    ~KeywordIndex() { pthread_mutex_destroy(&mutex); }

    void addKeywords(const std::vector<std::string>& words) {
        pthread_mutex_lock(&mutex);
        for (const auto& w : words) index[w]++;
        pthread_mutex_unlock(&mutex);
    }

    std::vector<std::pair<std::string,int>> getTopKeywords(int n) {
        pthread_mutex_lock(&mutex);
        std::vector<std::pair<std::string,int>> all(index.begin(), index.end());
        pthread_mutex_unlock(&mutex);
        std::sort(all.begin(), all.end(), [](const auto& a, const auto& b){
            return a.second > b.second;
        });
        if ((int)all.size() > n) all.resize(n);
        return all;
    }

    int uniqueCount() {
        pthread_mutex_lock(&mutex);
        int c = index.size();
        pthread_mutex_unlock(&mutex);
        return c;
    }

private:
    std::unordered_map<std::string,int> index;
    pthread_mutex_t mutex;
};
