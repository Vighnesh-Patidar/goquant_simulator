# goquant_simulator

This project is part of a recruitment assignment given by Goquant. It is a high-performance real-time trading simulator designed to connect to OKX's WebSocket feed, process live L2 order book data, and apply several financial models in real-time, including slippage, fees, market impact, and maker/taker probability.

## Overview

The simulator is designed with modular, thread-safe architecture. It features real-time data streaming, performance benchmarking, a GUI display, and logging support. The goal is to simulate realistic trade execution cost components using theoretical and rule-based models.

---

## Project Structure

```
goquant_simulator/
│
├── src/
│   ├── main.cpp                  # Main entry point
│   ├── gui.hpp / gui.cpp         # GUI implementation using SDL2 + Dear ImGui
│   ├── websocket/
│   │   └── websocket.hpp         # WebSocket client
│   ├── listener/
│   │   └── orderbook_listener.hpp # Singleton listener for order book snapshots
│   ├── models/
│   │   ├── slippage_model.hpp    # Linear regression slippage model
│   │   ├── fee_model.hpp         # Rule-based fee model
│   │   ├── market_impact.hpp     # Almgren-Chriss impact model
│   │   └── maker_taker_model.hpp # Logistic regression maker/taker model
│   └── utils/
│       └── logger.hpp            # Logger with timestamped logs
│
├── logs/
│   └── simulation.log            # Generated logs
│
├── Makefile                      # For building the project
└── README.md                     # This file
```

---

## Features

- Connects to ws.goquant real-time order book stream
- Extracts best bid/ask, calculates mid price
- Slippage model (linear regression)
- Fee model (tier-based rule engine)
- Market impact (Almgren-Chriss)
- Maker/taker prediction (logistic regression)
- Latency measurement
- Real-time SDL2 + Dear ImGui GUI
- Console output for CLI usage
- Logger that stores timestamped events

---

## Models

### 1. Slippage Model
- Type: Linear Regression
- Inputs: Exchange, symbol, order type, quantity, volatility, fee tier
- Output: USD slippage cost

### 2. Fee Model
- Type: Rule-Based
- Inputs: Fee tier, order type
- Output: USD fees

### 3. Market Impact Model
- Type: Almgren-Chriss (Analytical)
- Output: Permanent + Temporary impact, total cost

### 4. Maker/Taker Probability
- Type: Logistic Regression
- Inputs: Spread, volatility, order type
- Output: Probability of being a maker or taker

---

## GUI

- Built using **SDL2** and **Dear ImGui**
- Shows input metrics and computed outputs
- Refreshes at ~10Hz (controlled in main loop)
- Option to close GUI exits simulation gracefully

---

## Logging

- Logger implemented in `utils/logger.hpp`
- Logs to `logs/simulation.log`
- Captures lifecycle events, model calculations, and errors

---

## How to Build and Run

### Prerequisites

- C++17 or above
- SDL2
- Dear ImGui
- Make
- Linux-based system (tested on Manjaro)

### Build

```bash
make
```

### Run

```bash
./goquant_simulator
```

---

## Bottlenecks & Suggestions for Improvement

### Bottlenecks

1. **Single-threaded model evaluations**  
   All models run serially in the main loop which may bottleneck under high-frequency data.

2. **GUI refresh rate**  
   Even with throttling, GUI updates can cause frame drops if not decoupled from model evaluation.

3. **Logger overhead**  
   Writing to file synchronously on each tick may introduce micro-latency.

4. **WebSocket data burst**  
   Bursts of L2 updates may overwrite snapshots before processing.

### Suggestions for Improvement

1. **Threaded Model Execution**  
   Offload slippage, fees, impact, and maker/taker evaluations to worker threads.

2. **Frame Limiting**  
   Use a frame limiter or time budget system to regulate GUI and model processing independently.

3. **Async Logging**  
   Use an async logger or ring buffer for low-latency logging.

4. **Snapshot Queueing**  
   Queue snapshots with timestamps and process them in order to avoid data loss during high-load bursts.

5. **Advanced Models**  
   Integrate LSTM or reinforcement learning-based cost models for smarter simulation.

6. **Persistence**  
   Save logs in CSV or database format for later analysis.

---

## Acknowledgments

This project is part of a recruitment assignment provided by **Goquant**.
