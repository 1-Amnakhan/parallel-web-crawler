# Parallel Web Crawler — OS Project



A multithreaded C++ web crawler that demonstrates core Operating Systems concurrency concepts — POSIX threads, mutexes, semaphores, and atomic operations — through a practical, real-world application.



## Overview



This project is a **Parallel Web Crawler** — a program that automatically browses through web pages, follows links, and builds an index of keywords found across those pages. The key word is **parallel** — it does all of this using **4 threads running simultaneously** instead of one at a time.



Instead of crawling pages one after another, multiple worker threads pull URLs from a shared queue, fetch pages concurrently, extract links and keywords, and feed everything back into shared data structures — all while staying thread-safe.



A real-time **Qt GUI dashboard** visualizes the crawl as it happens: live stats, a table of crawled URLs, top keywords ranked by frequency, and a color-coded thread activity log.



---



## Core OS Concepts Demonstrated



| Concept | Where it's used |

|---|---|

| **POSIX Threads (pthreads)** | 4 worker threads created with `pthread\_create`, synchronized with `pthread\_join` |

| **Mutex Locks** | Protect every shared data structure (`URLQueue`, `VisitedSet`, `KeywordIndex`, `LogQueue`) |

| **Counting Semaphore** | Limits concurrent page fetches to 3 at a time |

| **Atomic Variables** | Lock-free counters for hot-path statistics (`pagesCrawled`, `errorCount`, etc.) |

| **Race Condition Prevention** | Atomic check-and-insert (`tryInsert`) prevents duplicate crawling |

| **Safe Termination Logic** | `inFlight` counter prevents threads from exiting prematurely while others are still working |



---



## How It Works



1\. The crawl starts with a small set of **seed URLs** pushed into a shared `URLQueue`

2\. Each of the 4 threads continuously pops a URL, checks depth limits, and verifies it hasn't been visited

3\. A semaphore allows only 3 threads to "fetch" a page at once, simulating responsible network usage

4\. The page's links are pushed back into the queue for other threads to pick up

5\. Keywords from the page content are extracted and added to a shared, thread-safe keyword index

6\. The crawl ends when the queue is empty **and** no thread is still mid-processing

7\. A Qt GUI polls all shared state every 500ms and updates the dashboard live



---


