# University IT Support Management System

A **C++ console-based simulation** of a university's centralized IT support unit. The system loads support requests, schedules them according to service priority and technician eligibility, processes cancellations, and generates an operational report.

This is an academic project for **CSAI 201 – Fall 2026, Zewail City**.

## Overview

The application models how a university IT support team handles three request types:

- **NR — Normal Request:** handled by a General Technician (GT).
- **SR — Specialist Request:** handled by a Specialist Technician (ST).
- **UR — Urgent Request:** handled by a GT first; an ST is used if no eligible GT is available.

Each request carries its original request time, location, problem code, and (for urgent requests) priority. The simulation tracks assignment, service start and finish times, waiting time, technician utilization, and accepted cancellations.

## Key Features

- Loads university locations, problem configurations, technician counts, service requests, and cancellation records from a text file.
- Validates request types, locations, problem codes, service categories, IDs, and time ordering.
- Uses centralized scheduling to assign eligible technicians.
- Supports waiting-ticket cancellation and cancellation of an NR ticket while it is in service.
- Provides **Interactive Mode** with a minute-by-minute system view.
- Provides **Silent Mode** without minute-by-minute pauses.
- Produces an output report in both modes.
- Reports request and completion counts, accepted cancellations, waiting and resolution times, technician busy time and utilization, and ticket counts by location.

## Scheduling Rules

At every simulation minute, the application processes events in this order:

1. Complete services due at the current minute and release their technicians.
2. Insert requests whose request time (`QT`) is the current minute, preserving input order.
3. Process cancellation records whose cancellation time (`CT`) is the current minute, preserving input order.
4. Assign waiting requests using the centralized scheduling policy.
5. In Interactive Mode, display the current system state and wait for Enter before advancing.

The centralized assignment policy is:

| Order | Request type | Technician eligibility | Scheduling rule |
|---|---|---|---|
| 1 | UR | GT first, then ST | Higher priority (`PR`) first; ties by earlier `QT`, then smaller `RID` |
| 2 | SR | ST only | First Come, First Served (FCFS) |
| 3 | NR | GT only | First Come, First Served (FCFS) |

For equal-time FCFS requests, the original input order is preserved. When multiple eligible technicians are available, the technician with the smallest ID is selected.

### Cancellation Behavior

- Only **NR** requests can be cancelled.
- A waiting NR request is removed from its waiting queue and marked as cancelled.
- An NR request that is already in service can be cancelled before its service finishes; its technician is released immediately.
- Cancellations for SR, UR, completed requests, unknown IDs, and requests that have not yet arrived are ignored.
- Service completion is processed before cancellations at the same minute. Therefore, a request completing at that minute cannot be cancelled.

## Data Structures and Design

The project uses custom linked-list implementations of `Queue` and `PriorityQueue`, with specialized classes derived from them for the system's lists.

- **FIFO Queues:** used for FCFS waiting requests and other sequential records.
- **Priority Queues:** used for urgent requests, technician selection, busy-technician ordering, and completed-ticket ordering.
- **Locations:** stored in an indexed array, as permitted by the project requirements.
- **Pointer-Based Records:** tickets and technicians are shared between lists as they move through the simulation rather than being duplicated.

### Main Classes

| Class / Module | Responsibility |
|---|---|
| `Organizer` | Coordinates input loading, simulation events, termination, and output generation. |
| `ITUnit` | Manages waiting queues and applies the centralized ticket-assignment rules. |
| `TechnicianLists` | Manages available ST/GT technicians and busy technicians. |
| `FileLoader` | Reads and validates the input file. |
| `Ticket` | Stores request details, timing information, technician assignment, and status. |
| `Technician` | Tracks technician type, current ticket, service timing, and busy time. |
| `UI` | Handles Interactive and Silent modes and displays simulation state. |
| `Location` / `ProblemConfiguration` | Store university locations and problem-category service durations. |

## Repository Structure

```text
University-IT-Support-Management-System/
│
├── 01_PROJECT_SOURCE/
│   ├── include/                 # Header files and data-structure classes
│   ├── src/                     # Application implementation
│   ├── tests/                   # Ticket, technician, and integration tests
│   ├── sample_input.txt         # Default sample input
│   ├── Phase_1_2_Visual_Studio.sln
│   ├── README_AR.txt            # Existing Arabic run instructions
│   └── TESTS_STATUS.txt         # Validation summary
│
├── 02_OFFICIAL_REQUIREMENTS/    # Project requirements and phase guidelines
├── 03_SUBMISSION_TEMPLATES/    # Submission templates and workload file
├── 04_PHASE2_SAMPLE_CASES/
│   ├── INPUTS/                  # Six Phase 2 sample scenarios
│   └── OUTPUTS/                 # Corresponding expected output files
├── 05_RUN_LOGS/                 # Recorded build, test, and run logs
│
└── IT_Support_Interactive_Presentation_v8/
    └── .../index.html           # Interactive project presentation
```

## Requirements

### Visual Studio

The supplied solution is configured for:

- Visual Studio 2026 (Solution format 18)
- MSVC Platform Toolset `v145`
- C++ language support
- Windows 10/11 SDK
- **Desktop development with C++** workload

### Build and Run with Visual Studio

1. Open `01_PROJECT_SOURCE/Phase_1_2_Visual_Studio.sln`.
2. Select **Debug** and **x64**.
3. Build the solution (`Ctrl + Shift + B`).
4. Run without debugging (`Ctrl + F5`).
5. Choose `I` for Interactive Mode or `S` for Silent Mode.
6. Enter the input and output filenames. Press Enter to use the defaults:
   - Input: `sample_input.txt`
   - Output: `output.txt`

Keep the input file in the project's working directory (`01_PROJECT_SOURCE`) or provide an appropriate path when prompted.

### Build with GCC

From the repository root, run:

```bash
g++ -Wall -Wextra -pedantic \
  -I01_PROJECT_SOURCE/include/core \
  -I01_PROJECT_SOURCE/include/lab \
  -I01_PROJECT_SOURCE/include/lists \
  -I01_PROJECT_SOURCE/include/system \
  -I01_PROJECT_SOURCE/include/ui \
  $(find 01_PROJECT_SOURCE/src -type f -name '*.cpp') \
  -o university_it_support
```

Then run:

```bash
./university_it_support
```

## Input File Format

The input file contains whitespace-separated values without comments. Its sections appear in this order:

```text
L
< L location names >
K
< K problem-category and duration rows >
< ST_count > < GT_count >
R
< R request records >
C
< C cancellation records >
```

Request records use one of these formats:

```text
NR QT RID LID PC
SR QT RID LID PC
UR QT RID LID PC PR
```

Cancellation records use:

```text
CT RID
```

### Input Parameters

- `QT`: Request time
- `CT`: Cancellation time
- `RID`: Request ID
- `LID`: University location ID
- `PC`: Problem code
- `PR`: Urgent-request priority
- `ST`: Service start time
- `AT`: Assignment time
- `FT`: Service finish time
- `WT`: Waiting time

Request records must be ordered by `QT`, and cancellation records by `CT`; records with equal times retain their file order.

Problem configurations define a category (`B` or `H`) and a positive service duration. NR and UR requests must use category `B`; SR requests must use category `H`.

See `01_PROJECT_SOURCE/sample_input.txt` and `04_PHASE2_SAMPLE_CASES/INPUTS/` for examples.

## Output

The generated report begins with the completed-ticket columns:

```text
FT RID QT WT ST AT TID LID
```

Completed tickets are ordered by ascending `FT`, then ascending `RID`.

The report also includes:

- Total requests by type and completed requests by type.
- Accepted cancellation count.
- Number of locations and technicians by type.
- Average waiting time and average resolution time.
- Individual and average technician busy time.
- Average technician utilization.
- Ticket counts by location.

Cancelled requests are excluded from average waiting-time and resolution-time calculations.

## Testing and Validation

The supplied `TESTS_STATUS.txt` and run logs record successful validation of:

- Application compilation with GCC.
- Ticket module tests.
- Technician module tests.
- Phase 2 integration tests.
- The official professor sample output.
- Interactive/Silent output equivalence.
- A 30-request simulation.
- Cancellation, same-minute event-ordering, and zero-request scenarios.

**Build Note:** The project files are configured for Visual Studio 2026 and toolset `v145`. The supplied validation report states that a native MSVC build was not available in its preparation environment, so the solution should also be built once on a Windows machine with the required Visual Studio components installed.

## Academic Sharing Notice

The supplied official course requirements prohibit publishing or sharing the project source code publicly before the final examinations. Keep this repository **private** until public release is permitted by the course instructions.

Before making the repository public, review submission files for personal information and remove generated IDE/build artifacts that do not belong in source control.

## License

No open-source license is currently specified. Do not assume that the code may be reused or redistributed.
