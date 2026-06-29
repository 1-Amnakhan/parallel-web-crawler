#pragma once
#include <string>
#include <vector>
#include <semaphore.h>
#include <unordered_map>
#include "URLQueue.h"
#include "VisitedSet.h"
#include "KeywordIndex.h"
#include "Stats.h"
#include "DummyWeb.h"
#include "LogQueue.h"

struct CrawlerArgs {
    URLQueue*     urlQueue;
    VisitedSet*   visitedSet;
    KeywordIndex* keywordIndex;
    Stats*        stats;
    LogQueue*     logQueue;
    sem_t*        fetchSemaphore;
    int           maxDepth;
    int           threadId;
    bool*         done;
    pthread_mutex_t* doneMutex;

    const std::unordered_map<std::string, FakePage>* dummyWeb;
};

FakePage* simulateFetch(
    const std::string& url,
    const std::unordered_map<std::string, FakePage>& web
);

std::vector<std::string> extractKeywords(const std::string& content);

void* crawlerWorker(void* arg);
