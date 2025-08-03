# 🧵 Multithreaded Producer-Consumer System (C++17)

This project simulates the classic **Producer-Consumer Problem** using **C++ multithreading**. It demonstrates how multiple producers and consumers can safely share a bounded buffer using mutexes and condition variables.

---

## 🚀 Features

- ✅ Multiple producers and consumers (user-defined)
- ✅ Shared **bounded buffer** with size limit
- ✅ **Thread-safe** using `std::mutex` and `std::condition_variable`
- ✅ Dynamic user input for:
  - Number of producer threads
  - Number of consumer threads
  - Total number of items to produce/consume
- ✅ Clean, graceful shutdown after task completion

---

## 🧠 Concepts Used

- `std::thread` – to create concurrent producer and consumer threads
- `std::mutex` – to synchronize access to shared buffer
- `std::condition_variable` – for thread-safe waiting/notifying
- `std::queue` – used as the shared buffer
- RAII and lock management with `std::unique_lock`

---

## 📦 Project Structure

ProducerConsumerSystem/
├── src/
│ └── main.cpp # Main logic
├── .gitignore # To ignore compiled files
└── README.md # Project overview

## How to compile 

g++ -std=c++17 src/main.cpp -o producer_consumer -pthread

## How to run 

./producer_consumer

## Author
Sakshi Shakya