#include "MainWindow.h"
#include <QScrollBar>
#include <QHeaderView>
#include <QString>

static QString threadColor(int id) {
    switch(id) {
        case 1: return "#4FC3F7";
        case 2: return "#81C784";
        case 3: return "#FFB74D";
        case 4: return "#CE93D8";
        default: return "#AAAAAA";
    }
}

// ── CrawlerRunner ─────────────────────────────────────────
void CrawlerRunner::run() {
    std::vector<CrawlerArgs> args(numThreads);
    for (int i = 0; i < numThreads; i++) {
        args[i].urlQueue       = urlQueue;
        args[i].visitedSet     = visitedSet;
        args[i].keywordIndex   = keywordIndex;
        args[i].stats          = stats;
        args[i].logQueue       = logQueue;
        args[i].fetchSemaphore = fetchSemaphore;
        args[i].maxDepth       = maxDepth;
        args[i].threadId       = i + 1;
        args[i].done           = done;
        args[i].doneMutex      = doneMutex;
        args[i].dummyWeb       = dummyWeb;
    }
    std::vector<pthread_t> threads(numThreads);
    for (int i = 0; i < numThreads; i++)
        pthread_create(&threads[i], NULL, crawlerWorker, &args[i]);
    for (int i = 0; i < numThreads; i++)
        pthread_join(threads[i], NULL);
    emit crawlFinished();
}

// ── MainWindow ────────────────────────────────────────────
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), runner(nullptr), crawling(false), hasStarted(false)
{
    ui.setupUi(this);
    pthread_mutex_init(&doneMutex, NULL);

    connect(ui.startButton, &QPushButton::clicked,
            this, &MainWindow::startCrawl);

    ui.urlTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui.urlTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui.urlTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    ui.urlTable->verticalHeader()->setVisible(false);

    ui.keywordTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui.keywordTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui.keywordTable->verticalHeader()->setVisible(false);

    refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout,
            this, &MainWindow::updateUI);
}

MainWindow::~MainWindow() {
    pthread_mutex_destroy(&doneMutex);
    if (hasStarted) sem_destroy(&fetchSemaphore);  // only destroy if sem_init was called
}

void MainWindow::startCrawl() {
    if (crawling) return;
    crawling = true;
    hasStarted = true;

    ui.startButton->setEnabled(false);
    ui.lblStatus->setText("● Crawling...");
    ui.lblStatus->setStyleSheet("color: #2E7D32; font-weight: bold;");
    ui.logArea->clear();
    ui.urlTable->setRowCount(0);

    done = false;
    dummyWeb = buildDummyWeb();
    sem_init(&fetchSemaphore, 0, 3);

    urlQueue.push("http://fakesite.com", 0);
    urlQueue.push("http://fakesite.com/threads", 0);

    logQueue.push(0, "[System] Dummy web loaded: " +
                  std::to_string(dummyWeb.size()) + " pages");
    logQueue.push(0, "[System] Launching 4 crawler threads...");

    refreshTimer->start(500);

    runner = new CrawlerRunner();
    runner->urlQueue       = &urlQueue;
    runner->visitedSet     = &visitedSet;
    runner->keywordIndex   = &keywordIndex;
    runner->stats          = &stats;
    runner->logQueue       = &logQueue;
    runner->fetchSemaphore = &fetchSemaphore;
    runner->done           = &done;
    runner->doneMutex      = &doneMutex;
    runner->dummyWeb       = &dummyWeb;
    runner->numThreads     = 4;
    runner->maxDepth       = 2;

    connect(runner, &CrawlerRunner::crawlFinished,
            this,   &MainWindow::onCrawlFinished);
    runner->start();
}

void MainWindow::updateUI() {
    // Update stat labels
    ui.lblPagesCrawled ->setText(QString::number(stats.pagesCrawled));
    ui.lblActiveThreads->setText(QString::number(stats.activeThreads));
    ui.lblDuplicates   ->setText(QString::number(stats.duplicatesFound));
    ui.lblErrors       ->setText(QString::number(stats.errorCount));
    ui.lblKeywords     ->setText(QString::number(keywordIndex.uniqueCount()));

    // Drain and display log messages
    auto messages = logQueue.drain();
    for (const auto& msg : messages) {
        QString color = threadColor(msg.threadId);
        QString html = "<span style='color:" + color + ";'>" +
                       QString::fromStdString(msg.text).toHtmlEscaped() +
                       "</span>";
        ui.logArea->append(html);
    }
    ui.logArea->verticalScrollBar()->setValue(
        ui.logArea->verticalScrollBar()->maximum());

    // Update keyword table
    auto topKw = keywordIndex.getTopKeywords(15);
    ui.keywordTable->setRowCount((int)topKw.size());
    for (int i = 0; i < (int)topKw.size(); i++) {
        ui.keywordTable->setItem(i, 0,
            new QTableWidgetItem(QString::fromStdString(topKw[i].first)));
        auto* c = new QTableWidgetItem(QString::number(topKw[i].second));
        c->setTextAlignment(Qt::AlignCenter);
        ui.keywordTable->setItem(i, 1, c);
    }

    // Update URL table — NEW: reads from stats.crawlHistory
    auto history = stats.getHistory();
    ui.urlTable->setRowCount((int)history.size());
    for (int i = 0; i < (int)history.size(); i++) {
        ui.urlTable->setItem(i, 0,
            new QTableWidgetItem(QString::fromStdString(history[i].url)));
        auto* d = new QTableWidgetItem(QString::number(history[i].depth));
        d->setTextAlignment(Qt::AlignCenter);
        ui.urlTable->setItem(i, 1, d);
        auto* t = new QTableWidgetItem("T-" + QString::number(history[i].threadId));
        t->setTextAlignment(Qt::AlignCenter);
        ui.urlTable->setItem(i, 2, t);
    }
    if (!history.empty())
        ui.urlTable->scrollToBottom();
}

void MainWindow::onCrawlFinished() {
    refreshTimer->stop();
    updateUI();

    ui.lblStatus->setText("● Crawl Complete");
    ui.lblStatus->setStyleSheet("color: #1565C0; font-weight: bold;");

    logQueue.push(0, "[System] ══════ CRAWL COMPLETE ══════");
    logQueue.push(0, "[System] Pages: " +
                  std::to_string(stats.pagesCrawled.load()) +
                  " | Dupes: " + std::to_string(stats.duplicatesFound.load()) +
                  " | Errors: " + std::to_string(stats.errorCount.load()));
    updateUI();

    crawling = false;
    if (runner) { runner->deleteLater(); runner = nullptr; }
}
