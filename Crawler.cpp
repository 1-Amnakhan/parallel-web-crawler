#include "Crawler.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <unistd.h>

static void log(CrawlerArgs* args, const std::string& msg) {
    std::cout << msg << "\n";
    if (args->logQueue) {
        args->logQueue->push(args->threadId, msg);
    }
}

FakePage* simulateFetch(
    const std::string& url,
    const std::unordered_map<std::string, FakePage>& web)
{
    auto it = web.find(url);
    if (it == web.end()) return nullptr;
    usleep(200000);
    return const_cast<FakePage*>(&it->second);
}

std::vector<std::string> extractKeywords(const std::string& content) {
    std::vector<std::string> keywords;
    std::istringstream iss(content);
    std::string word;
    while (iss >> word) {
        std::string clean;
        for (char c : word) {
            if (std::isalpha(c)) clean += std::tolower(c);
        }
        if (clean.size() > 4) keywords.push_back(clean);
    }
    return keywords;
}

void* crawlerWorker(void* arg) {
    CrawlerArgs* args = static_cast<CrawlerArgs*>(arg);
    args->stats->activeThreads++;
    log(args, "[Thread " + std::to_string(args->threadId) + "] Started");

    while (true) {
        pthread_mutex_lock(args->doneMutex);
        bool shouldStop = *(args->done);
        pthread_mutex_unlock(args->doneMutex);
        if (shouldStop) break;

        URLItem item;
        if (!args->urlQueue->pop(item)) {
            usleep(300000);
            // Only declare done when queue is empty AND no thread is mid-processing
            if (args->urlQueue->isEmpty() && args->stats->inFlight == 0) {
                pthread_mutex_lock(args->doneMutex);
                *(args->done) = true;
                pthread_mutex_unlock(args->doneMutex);
                break;
            }
            continue;
        }
        args->stats->inFlight++;  // item popped, now in-flight

        if (item.depth > args->maxDepth) {
            log(args, "[Thread " + std::to_string(args->threadId) +
                "] Skipping (too deep, depth=" + std::to_string(item.depth) +
                "): " + item.url);
            args->stats->inFlight--;
            continue;
        }

        if (!args->visitedSet->tryInsert(item.url)) {
            args->stats->duplicatesFound++;
            log(args, "[Thread " + std::to_string(args->threadId) +
                "] Duplicate skipped: " + item.url);
            args->stats->inFlight--;
            continue;
        }

        sem_wait(args->fetchSemaphore);
        log(args, "[Thread " + std::to_string(args->threadId) +
            "] Fetching (depth=" + std::to_string(item.depth) +
            "): " + item.url);

        FakePage* page = simulateFetch(item.url, *args->dummyWeb);
        sem_post(args->fetchSemaphore);

        if (!page) {
            args->stats->errorCount++;
            log(args, "[Thread " + std::to_string(args->threadId) +
                "] ERROR: page not found: " + item.url);
            args->stats->inFlight--;
            continue;
        }

        args->stats->pagesCrawled++;
        args->stats->addEntry(item.url, item.depth, args->threadId); // only genuinely crawled pages

        for (const auto& link : page->links) {
            if (!args->visitedSet->contains(link)) {
                args->urlQueue->push(link, item.depth + 1);
            }
        }
        args->stats->inFlight--;  // done processing this item and its children

        std::vector<std::string> keywords = extractKeywords(page->content);
        args->keywordIndex->addKeywords(keywords);

        log(args, "[Thread " + std::to_string(args->threadId) +
            "] Done: " + item.url +
            " | Links: " + std::to_string(page->links.size()) +
            " | Keywords: " + std::to_string(keywords.size()));
    }

    args->stats->activeThreads--;
    log(args, "[Thread " + std::to_string(args->threadId) + "] Exiting");
    return nullptr;
}
