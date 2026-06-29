# `cv.wait` with Predicate in C++ — Complete Explanation

---

## The Problem: Why plain `wait()` is dangerous

Before explaining the predicate version, you need to understand **spurious wakeups**.

A **spurious wakeup** is when `wait()` returns even though nobody called `notify_one()` or `notify_all()`. This isn't a C++ bug — it's a known behavior of the underlying OS primitives (POSIX pthreads, for example, explicitly allows this). The standard acknowledges it and puts the burden on *you* to handle it.

So if you write this:

```cpp
std::unique_lock<std::mutex> lock(mtx);
cv.wait(lock);  // ⚠️ UNSAFE
doWork();       // may run even though condition isn't ready
```

Your thread can wake up, see the world in a half-ready state, and proceed incorrectly. Nasty, rare, hard-to-reproduce bugs.

---

## The Fix: `wait` with a Predicate

```cpp
std::unique_lock<std::mutex> lock(mtx);
cv.wait(lock, [] { return dataReady; });  // ✅ SAFE
```

The predicate version is **exactly equivalent** to writing this loop yourself:

```cpp
while (!dataReady) {
    cv.wait(lock);
}
```

Every time the thread wakes up — whether from a real notify or a spurious wakeup — it re-checks the condition. If it's false, it goes back to sleep. Simple, but critical.

---

## Full Working Example

```cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
bool dataReady = false;

void producer() {
    std::this_thread::sleep_for(std::chrono::milliseconds(100)); // simulate work
    {
        std::lock_guard<std::mutex> lock(mtx);
        dataReady = true;
    }
    cv.notify_one();
}

void consumer() {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [] { return dataReady; });  // safe: re-checks on every wakeup
    std::cout << "Data is ready, processing...\n";
}

int main() {
    std::thread t1(consumer);
    std::thread t2(producer);
    t1.join();
    t2.join();
}
```

---

## What Makes the Predicate Version Special — 3 Guarantees

| Property | Plain `wait()` | `wait(lock, pred)` |
|---|---|---|
| Handles spurious wakeups | ❌ No | ✅ Yes — loops internally |
| Checks condition before sleeping | ❌ No | ✅ Yes — won't sleep if already true |
| Readable intent | ❌ Requires manual while loop | ✅ Condition is right there |

> **Note on the second row:** If `dataReady` is already `true` when the consumer calls `wait()`, the predicate version **won't sleep at all** — it just proceeds. Plain `wait()` would block unconditionally.

---

## The Mental Model

> `cv.wait(lock, pred)` means: *"I want to proceed only when `pred()` is true. Put me to sleep until then, but keep checking — don't trust any single wakeup."*

It enforces the **"always check the condition, not the notification"** rule. Notifications are hints, not guarantees.

---

## One Common Pitfall

The predicate **must be checked under the same mutex** that protects the shared state. If you read `dataReady` in the predicate without the lock being held, you have a data race.

`wait()` holds the lock for you when it calls the predicate — that's why it takes a `unique_lock`, not a `lock_guard`. It needs to atomically **unlock → sleep** and **relock → check**.
