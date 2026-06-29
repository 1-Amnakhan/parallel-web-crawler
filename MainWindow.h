#pragma once
#include <QMainWindow>
#include <QTimer>
#include <QThread>
#include <semaphore.h>
#include <pthread.h>
#include "ui_MainWindow.h"
#include "URLQueue.h"
#include "VisitedSet.h"
#include "KeywordIndex.h"
#include "Stats.h"
#include "LogQueue.h"
#include "DummyWeb.h"
#include "Crawler.h"

class CrawlerRunner : public QThread {
    Q_OBJECT
public:
    URLQueue*     urlQueue;
    VisitedSet*   visitedSet;
    KeywordIndex* keywordIndex;
    Stats*        stats;
    LogQueue*     logQueue;
    sem_t*        fetchSemaphore;
    bool*         done;
    pthread_mutex_t* doneMutex;
    const std::unordered_map<std::string, FakePage>* dummyWeb;
    int numThreads;
    int maxDepth;
    void run() override;
signals:
    void crawlFinished();
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void startCrawl();
    void updateUI();
    void onCrawlFinished();

private:
    Ui::MainWindow ui;

    QTimer* refreshTimer;
    CrawlerRunner* runner;
    bool crawling;
    bool hasStarted;

    URLQueue     urlQueue;
    VisitedSet   visitedSet;
    KeywordIndex keywordIndex;
    Stats        stats;
    LogQueue     logQueue;
    sem_t        fetchSemaphore;
    bool         done;
    pthread_mutex_t doneMutex;
    std::unordered_map<std::string, FakePage> dummyWeb;
};
