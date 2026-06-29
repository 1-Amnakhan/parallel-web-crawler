#pragma once
#include <atomic>
#include <vector>
#include <string>
#include <pthread.h>

// Represents one successfully crawled URL — used to populate the URL table in GUI
struct CrawlEntry {
    std::string url;
    int depth;
    int threadId;
};

struct Stats {
    std::atomic<int> pagesCrawled{0};
    std::atomic<int> duplicatesFound{0};
    std::atomic<int> errorCount{0};
    std::atomic<int> activeThreads{0};
    std::atomic<int> inFlight{0};        // tracks items popped but not yet finished

    // Recent crawl history for the URL table in the GUI
    std::vector<CrawlEntry> crawlHistory;
    pthread_mutex_t historyMutex = PTHREAD_MUTEX_INITIALIZER;

    void addEntry(const std::string& url, int depth, int threadId) {
        pthread_mutex_lock(&historyMutex);
        crawlHistory.push_back({url, depth, threadId});
        pthread_mutex_unlock(&historyMutex);
    }

    std::vector<CrawlEntry> getHistory() {
        pthread_mutex_lock(&historyMutex);
        auto copy = crawlHistory;
        pthread_mutex_unlock(&historyMutex);
        return copy;
    }
};
