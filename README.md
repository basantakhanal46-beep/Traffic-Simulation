# Traffic Signal Simulation

First semester BIT project (BIT106CO) in C. Models a four-way road intersection (North, South, East, West) in the console.

## Current Progress (~40%)

Done so far:
- `Lane` structure for all four directions (`name`, `vehicles`, `signal`, `waitingTime`, `served`)
- Initializing lanes with North starting on GREEN
- Console menu (`switch` + `do-while` loop)
- Manual vehicle entry for each lane (ignores negative input)
- Display current signal status (RED / YELLOW / GREEN) and total waiting vehicles
- Basic signal change (GREEN -> YELLOW -> RED, next direction gets GREEN)

Not done yet (~60%):
- Random vehicle generation with `rand()`
- Automatic signal cycles and green/yellow timers (`runGreenPhase`, `runYellowPhase`)
- Removing vehicles as they pass during GREEN and counting `served`
- Waiting time calculation (`updateWaitingTime`)
- Final statistics and average waiting time (`showStatistics`)
- Saving results to a file

## How to run

```bash
gcc traffic_signal_simulation.c -o traffic_signal_simulation
./traffic_signal_simulation
```
