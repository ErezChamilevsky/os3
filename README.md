# Concurrent News Broadcasting System (Multithreading in C/C++)

## Overview
This project simulates a **concurrent news broadcasting pipeline** using **multithreading and synchronization mechanisms** in C/C++.  
The system models how news stories are **produced, categorized, processed, and displayed** using multiple cooperating threads.

The goal of the project is to demonstrate practical experience with:

- Concurrent programming
- Thread synchronization
- Inter-thread communication
- Producer–Consumer design patterns
- Systems programming in C/C++

---

## System Architecture
<img width="600" height="400" alt="system_architecture" src="https://github.com/user-attachments/assets/2bfd224f-9d25-44ac-94cf-da3380f57378" />

<!-- Replace diagram.png with your diagram file -->
<p align="center">
  <img src="diagram.png" width="700"/>
</p>

The system is composed of several concurrent components working as a processing pipeline:
Producers → Dispatcher → Co-Editors → Screen Manager

### Components

#### Producers
Multiple producer threads generate news messages in the format:
Producer <id> <type> <counter>
Example: Producer 2 SPORTS 0


Each producer sends messages to the **Dispatcher** through its own private queue.

---

#### Dispatcher
The Dispatcher thread:

- Continuously scans producer queues
- Uses a **Round-Robin scheduling algorithm**
- Categorizes messages by type

Messages are forwarded to dedicated queues based on category:

- SPORTS → Sports queue
- NEWS → News queue
- WEATHER → Weather queue

---

#### Co-Editors
Each message category has its own **Co-Editor thread**.

Responsibilities:
- Receive messages from the Dispatcher
- Simulate editing work (0.1 second delay)
- Forward edited messages to the shared queue for the Screen Manager

---

#### Screen Manager
The Screen Manager:

- Receives processed messages from the shared queue
- Prints them to the console
- Terminates after receiving completion signals from all editors

---

## Synchronization Design

### Thread-Safe Bounded Buffer

The buffer is implemented using classic synchronization primitives:
- Binary semaphore (mutex) for mutual exclusion
- Counting semaphores for tracking available slots and items

This prevents:
- Race conditions
- Buffer overflows
- Reading from empty buffers
- Concurrency Patterns Used
- Producer–Consumer Pattern
- Pipeline Processing
- Round-Robin Scheduling
- Thread-safe shared queues

### Project goal

This project was developed as part of a Concurrent Programming and Synchronization Mechanisms assignment,
focusing on designing a robust multithreaded system and understanding the performance and complexity of synchronization constructs.
