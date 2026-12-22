# Insurance Claim Fraud Detection (C++ Naive Bayes)

**Kavitha S** | 711526BCS128 | Kalaignar Karunanidhi Institute of Technology | 2026-2027

`index.html` is the website (live demo, graphs, diagrams). `fraud_detection.cpp` is the program.

## Run
    g++ -std=c++11 fraud_detection.cpp -o fraud_detection
    ./fraud_detection

## Flow
```mermaid
flowchart TD
 A[Claim input] --> B{Valid?}
 B -- No --> C[Invalid input]
 B -- Yes --> D[Naive Bayes scores]
 D --> E{Suspicious > Genuine?}
 E -- Yes --> F[Flag for human review]
 E -- No --> G[No flag]
```

Educational prototype with synthetic data. Not proof of fraud.
