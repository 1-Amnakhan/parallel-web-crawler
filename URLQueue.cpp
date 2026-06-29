#include "URLQueue.h"

URLQueue::URLQueue() {
    pthread_mutex_init(&mutex, NULL);
}
URLQueue::~URLQueue() {
    pthread_mutex_destroy(&mutex);
}
void URLQueue::push(const std::string& url, int depth) {
    pthread_mutex_lock(&mutex);
    queue.push({url, depth});
    pthread_mutex_unlock(&mutex);
}
bool URLQueue::pop(URLItem& item) {
    pthread_mutex_lock(&mutex);
    if (queue.empty()) {
        pthread_mutex_unlock(&mutex);
        return false;
    }
    item = queue.front();
    queue.pop();
    pthread_mutex_unlock(&mutex);
    return true;
}
bool URLQueue::isEmpty() {
    pthread_mutex_lock(&mutex);
    bool e = queue.empty();
    pthread_mutex_unlock(&mutex);
    return e;
}
int URLQueue::size() {
    pthread_mutex_lock(&mutex);
    int s = queue.size();
    pthread_mutex_unlock(&mutex);
    return s;
}
