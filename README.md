# ATmega16-CPU-Scheduler

A small **CPU scheduler** for the ATmega16 microcontroller, written in C and AVR Assembly, with five selectable scheduling algorithms: Round Robin (default), FCFS, SJF, SRTF and Priority.

The project demonstrates basic operating system concepts: process management, preemptive scheduling, timer interrupts and context switching, running on a microcontroller.

<div align="center">

<img src="docs/images/preview.gif" alt="Demo" width="100%">

<em>Round Robin (default policy): navigating the LCD pages with the NEXT and PREVIOUS buttons. <a href="docs/images/preview-cut.mp4">Full-quality video</a>.</em>

<br><br>

<img src="docs/images/circuit.png" alt="Circuit" width="100%">

</div>

## Scheduling Algorithms

All five are built into one firmware. It starts with Round Robin, and each press of the **POLICY** button (PD4) restarts it with the next one, in the order below. Timing metrics and counters start fresh after each switch.

| Policy | Algorithm | Picks next | Preempts when |
|---|---|---|---|
| `RR` (default) | Round Robin | First in the queue | The 10-tick quantum expires and another task is ready |
| `FCFS` | First Come, First Served | First in the queue | Never |
| `SJF` | Shortest Job First | Shortest declared burst | Never |
| `SRTF` | Shortest Remaining Time First | Shortest remaining time | A ready task has less time remaining |
| `PRIORITY` | Preemptive Priority | Lowest priority number | A ready task has higher priority |

Ties go to the task that queued first. Under every policy, a task gives up the CPU when it goes to sleep.

Each task repeats a cycle of work and sleep, so one work phase counts as one CPU burst. Bursts and priorities are declared in `src/main.c`:

| Task | Burst (ticks, estimated) | Priority (lower is higher) | Sleep (ticks) |
|---|---|---|---|
| Task 1 | 6 | 3 | 30 |
| Task 2 | 12 | 1 | 60 |
| Task 3 | 18 | 2 | 90 |

All tasks are ready at startup and are queued in the order 3, 2, 1.

## Gantt Charts

Each chart shows which task owned the CPU on each 10 ms tick, taken from the UART log of a Proteus run.

### All Policies in One Run

Switching policies with the POLICY button during one simulation. Dashed lines mark each switch.

![Gantt chart of all five policies](docs/gantt/all.png)

### Round Robin

![Round Robin Gantt chart](docs/gantt/round_robin.png)

### First Come, First Served

![FCFS Gantt chart](docs/gantt/fcfs.png)

### Shortest Job First

![SJF Gantt chart](docs/gantt/sjf.png)

### Shortest Remaining Time First

![SRTF Gantt chart](docs/gantt/srtf.png)

### Preemptive Priority

![Priority Gantt chart](docs/gantt/priority.png)

The raw logs are in [`logs/`](logs).

## Policy Comparison

Average waiting, turnaround and response time of each task under each policy (lower is better), plus how the CPU time was shared and how long each run lasted.

![Comparison of timing metrics](docs/comparison/all.png)

## Features

- **Modular policies:** each algorithm lives in its own file behind a shared interface (`scheduling_policy.h`).
- **Preemptive context switching:** registers and stack pointers are saved and restored in AVR Assembly.
- **Process management:** each process has its own Process Control Block (PCB) and stack.
- **Timer interrupts:** Timer1 in CTC mode generates a scheduler tick every ~10 ms.
- **Three tasks:** each task does some work, lights its LED, then sleeps for a number of ticks.
- **Task blocking:** a task can sleep for a given number of ticks and is woken up automatically.
- **Idle task:** runs only when no other task is ready, and is the only code that updates the LCD.
- **Timing metrics:** average waiting, turnaround and response time for each task.
- **UART execution log:** the owner of every tick is sent over serial and can be plotted as a Gantt chart.
- **LCD monitor with 8 pages:** switch between them with the NEXT and PREVIOUS buttons (INT0 / INT1).

## LCD Pages

| Page | Content |
|---|---|
| 1 | Last task that ran and the state of each task (`R` ready, `B` blocked) |
| 2 | Ticks each process has used (P1, P2, P3, idle) |
| 3 | Scheduler statistics: total ticks and context switches |
| 4 | Configuration: active policy (and quantum for Round Robin) |
| 5 | Stack usage of each process (bytes) |
| 6 | Average waiting time of tasks 1–3 (ticks) |
| 7 | Average turnaround time of tasks 1–3 (ticks) |
| 8 | Average response time of tasks 1–3 (ticks) |

Each work phase counts as one job. Waiting is turnaround minus the ticks the job ran, and response is the time from becoming ready to first getting the CPU.

The screenshots below show the Round Robin build.

| Page 1 | Page 2 | Page 3 |
|---|---|---|
| ![Page 1](docs/images/page-1.png) | ![Page 2](docs/images/page-2.png) | ![Page 3](docs/images/page-3.png) |

| Page 4 | Page 5 | LEDs running |
|---|---|---|
| ![Page 4](docs/images/page-4.png) | ![Page 5](docs/images/page-5.png) | ![Simulation](docs/images/simulation.png) |

## Hardware Configuration

The project targets the **ATmega16** at **8 MHz**.

| Component | Connection |
|---|---|
| LED 1 | PA0 |
| LED 2 | PA1 |
| LED 3 | PA2 |
| LCD RS | PB0 |
| LCD Enable | PB1 |
| LCD D4–D7 | PB2–PB5 |
| NEXT button | PD2 / INT0 |
| PREVIOUS button | PD3 / INT1 |
| POLICY button | PD4 |
| Virtual Terminal RXD | PD1 / TXD |

- Buttons connect the pin to **ground**. The internal pull-up resistors are used.
- LCD RW must be connected to ground.
- Timer1 uses CTC mode, prescaler 1024 and compare value 77, giving a tick of about **10 ms**.
- The Round Robin time quantum is **10 ticks** (about 100 ms).
- Stack sizes: 128 bytes per task and 200 bytes for the idle task.

## Project Structure

```text
📁
├── 📁 docs
│   ├── 📁 comparison
│   ├── 📁 gantt
│   └── 📁 images
├── 📁 logs
├── 📁 simulation
│   └── 📄 Scheduler.pdsprj
├── 📁 src
│   ├── 📁 hardware
│   │   ├── 📄 context_switch.c
│   │   ├── 📄 context_switch.h
│   │   ├── 📄 context_switch.S
│   │   ├── 📄 display_manager.c
│   │   ├── 📄 display_manager.h
│   │   ├── 📄 lcd.c
│   │   ├── 📄 lcd.h
│   │   ├── 📄 timer.c
│   │   ├── 📄 timer.h
│   │   ├── 📄 uart.c
│   │   └── 📄 uart.h
│   ├── 📁 kernel
│   │   ├── 📄 metrics.c
│   │   ├── 📄 metrics.h
│   │   ├── 📄 process.c
│   │   ├── 📄 process.h
│   │   ├── 📄 queue.c
│   │   ├── 📄 queue.h
│   │   ├── 📄 scheduler.c
│   │   ├── 📄 scheduler.h
│   │   ├── 📄 scheduler_stats.c
│   │   └── 📄 scheduler_stats.h
│   ├── 📁 policies
│   │   ├── 📄 fcfs.c
│   │   ├── 📄 policy.c
│   │   ├── 📄 priority.c
│   │   ├── 📄 round_robin.c
│   │   ├── 📄 scheduling_policy.h
│   │   ├── 📄 sjf.c
│   │   └── 📄 srtf.c
│   ├── 📁 tasks
│   │   ├── 📄 task1.c
│   │   ├── 📄 task2.c
│   │   └── 📄 task3.c
│   └── 📄 main.c
├── 📁 tools
│   ├── 📄 compare.py
│   └── 📄 gantt.py
├── ⚖️ LICENSE
├── 📄 Makefile
├── 📘 README.md
└── 📝 requirements.txt
```
> Generated using [Tree Printer](https://github.com/AmirmasoudCS/Tree-Printer.git)

## Installation

You need the AVR-GCC toolchain (with AVR-libc), GNU Make, Git to clone the repository, and Proteus to run the simulation. Python 3 with Matplotlib is only needed to draw Gantt charts.

The steps below are for **Windows with MSYS2 UCRT64**.

### 1. Install MSYS2

Download and install MSYS2 from https://www.msys2.org/, then open the **MSYS2 UCRT64** terminal.

### 2. Install the AVR toolchain and Make

```bash
pacman -Syu
```

If the terminal closes during the update, reopen UCRT64 and run it again. Then install the tools:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-avr-toolchain make git
```

### 3. Check the installation

```bash
avr-gcc --version
avr-objcopy --version
make --version
```

All three commands must run without errors.

## Building

Always build from the **MSYS2 UCRT64 terminal**. `avr-gcc` does not work correctly from PowerShell.

```bash
git clone https://github.com/AmirmasoudCS/ATmega16-CPU-Scheduler.git
cd ATmega16-CPU-Scheduler
make
```

To build an existing copy, change to its folder first, for example `cd /d/Projects/ATmega16-CPU-Scheduler`.

The build creates `build/main.elf` and `build/main.hex`. For a clean rebuild, run `make clean` and then `make`.

To change the Round Robin quantum, edit `RR_QUANTUM_TICKS` in `src/policies/round_robin.c` and update the LCD name string in the same file.

### Build mode

`src/main.c` has a `BOOT_MODE` setting (default **5**). In this mode the firmware runs normally, and after an unexpected restart it shows crash information on the LCD (restart count, last process, stack usage) before continuing. The other values are test modes used during development:

| Value | Behaviour |
|---|---|
| 0 | Normal firmware |
| 1 | LCD and buttons only, no scheduler |
| 2 | Scheduler and LEDs only, LCD not updated |
| 3 | Normal firmware with the button interrupts off |
| 4 | Normal firmware, always shows the crash information for 2.5 s at startup |
| 5 | Normal firmware, shows the crash information only after a restart |

## Simulation (Proteus)

1. Open `simulation/Scheduler.pdsprj` in Proteus.
2. Double-click the ATmega16 and set **Program File** to `build/main.hex`.
3. Make sure the ATmega16 runs at **8 MHz**. The project file selects the internal 8 MHz oscillator through the CKSEL fuses.
4. Start the simulation.

The three LEDs show the tasks working and sleeping. The LCD shows scheduler and process information. Use the **NEXT** and **PREVIOUS** buttons to move between pages.

## Generating Gantt Charts

1. In Proteus, add a **Virtual Terminal** (Virtual Instruments Mode) and connect its **RXD** to **PD1**.
2. Set it to **9600** baud, 8 data bits, no parity, 1 stop bit.
3. Run the simulation from the start, pause it, and copy the terminal text into a file such as `logs/sjf.txt`. In the log, `1`–`3` are the tasks, `.` is idle and each restart starts with `#NAME;`. The chart shows every run in the log, with a dashed line and the policy name where it changes.
4. From the project folder, in PowerShell or any terminal with Python:

```powershell
python -m pip install matplotlib
python tools/gantt.py logs/sjf.txt
```

The chart is saved as `docs/gantt/sjf.png`. It shows the first 200 ticks of each run; add a number after the file name to change that, for example `python tools/gantt.py logs/sjf.txt 500`.

## Comparing Policies

Each time the POLICY button is pressed, the averages of the run that is ending are written to the terminal. Run each policy for a similar length of time, press the button after each one (including the last), copy the terminal into `logs/all.txt` and run:

```powershell
python tools/compare.py logs/all.txt
```

The chart is saved as `docs/comparison/all.png`.

## Troubleshooting

- **`make` fails without any error message:** you are probably in PowerShell. Use the MSYS2 UCRT64 terminal.
- **A flood of errors mentioning a header including itself:** a `.h` file contains the contents of a `.c` file. Check that each file is in the right folder with the right content.
- **Changes do not seem to take effect:** run `make clean`, build again, and check that Proteus loads `build/main.hex`.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.