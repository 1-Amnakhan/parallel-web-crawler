#pragma once
#include <string>
#include <vector>
#include <unordered_map>

struct FakePage {
    std::string content;
    std::vector<std::string> links;
};

inline std::unordered_map<std::string, FakePage> buildDummyWeb() {
    std::unordered_map<std::string, FakePage> web;

    web["http://fakesite.com"] = {
        "Welcome to FakeSite. This website covers topics about "
        "operating systems processes threads scheduling memory management "
        "and computer science education for students.",
        {
            "http://fakesite.com/os",
            "http://fakesite.com/threads",
            "http://fakesite.com/memory",
            "http://fakesite.com/about"
        }
    };

    web["http://fakesite.com/os"] = {
        "Operating systems manage hardware and software resources. "
        "Process management scheduling algorithms round robin "
        "priority scheduling shortest job first are all important concepts. "
        "The kernel is the core of every operating system.",
        {
            "http://fakesite.com/processes",
            "http://fakesite.com/scheduling",
            "http://fakesite.com"
        }
    };

    web["http://fakesite.com/threads"] = {
        "Threads are lightweight processes that share memory. "
        "Multithreading allows concurrent execution of tasks. "
        "POSIX threads pthreads are used in Linux programming. "
        "Synchronization using mutex semaphore prevents race conditions. "
        "Deadlock occurs when threads wait for each other forever.",
        {
            "http://fakesite.com/synchronization",
            "http://fakesite.com/deadlock",
            "http://fakesite.com/os"
        }
    };

    web["http://fakesite.com/memory"] = {
        "Memory management includes paging segmentation virtual memory. "
        "Page tables map virtual addresses to physical addresses. "
        "Memory allocation deallocation is handled by the operating system. "
        "Cache memory improves performance through locality of reference.",
        {
            "http://fakesite.com/virtual-memory",
            "http://fakesite.com/os"
        }
    };

    web["http://fakesite.com/processes"] = {
        "A process is a program in execution with its own address space. "
        "Process states include running waiting ready terminated. "
        "Process control block stores process information. "
        "Interprocess communication using pipes shared memory sockets.",
        {
            "http://fakesite.com/ipc",
            "http://fakesite.com/scheduling"
        }
    };

    web["http://fakesite.com/scheduling"] = {
        "CPU scheduling decides which process runs next. "
        "Round robin scheduling gives equal time to each process. "
        "Priority scheduling runs high priority processes first. "
        "Multilevel queue scheduling separates processes by category. "
        "Context switching saves and restores process state.",
        {
            "http://fakesite.com/processes",
            "http://fakesite.com/os"
        }
    };

    web["http://fakesite.com/synchronization"] = {
        "Synchronization prevents race conditions in concurrent programs. "
        "Mutex locks allow only one thread into a critical section. "
        "Semaphores are integer variables used for signaling between threads. "
        "Monitors provide high level synchronization abstractions. "
        "Condition variables allow threads to wait for specific conditions.",
        {
            "http://fakesite.com/deadlock",
            "http://fakesite.com/threads"
        }
    };

    web["http://fakesite.com/deadlock"] = {
        "Deadlock is a situation where threads are stuck waiting forever. "
        "Four conditions for deadlock mutual exclusion hold and wait "
        "no preemption circular wait must all be present. "
        "Deadlock prevention avoidance detection and recovery are strategies. "
        "Bankers algorithm is used for deadlock avoidance.",
        {
            "http://fakesite.com/synchronization",
            "http://fakesite.com/threads"
        }
    };

    web["http://fakesite.com/virtual-memory"] = {
        "Virtual memory allows processes to use more memory than physically available. "
        "Demand paging loads pages only when needed reducing memory usage. "
        "Page fault occurs when a required page is not in memory. "
        "Thrashing happens when excessive page faults slow the system.",
        {
            "http://fakesite.com/memory",
            "http://fakesite.com/os"
        }
    };

    web["http://fakesite.com/ipc"] = {
        "Interprocess communication allows processes to share data. "
        "Pipes provide one way communication between related processes. "
        "Named pipes allow communication between unrelated processes. "
        "Shared memory is the fastest form of interprocess communication. "
        "Message queues allow asynchronous communication between processes.",
        {
            "http://fakesite.com/processes",
            "http://fakesite.com/threads"
        }
    };

    web["http://fakesite.com/about"] = {
        "About FakeSite. This is a dummy website created for testing "
        "the parallel web crawler project for operating systems course. "
        "The crawler demonstrates multithreading synchronization and "
        "concurrent programming concepts.",
        {
            "http://fakesite.com"
        }
    };

    return web;
}
