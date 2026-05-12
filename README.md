# OS Hardware Monitor

Live system monitor that reads **real Windows statistics** through the Win32 API and displays them in a refreshing console UI.

Built in **C++17** to practice OOP design while interacting directly with the operating system — no simulated data.

## What it monitors

| Resource | Win32 API used |
|---|---|
| RAM (total / used / free) | `GlobalMemoryStatusEx` |
| CPU usage | `GetSystemTimes` (delta-based calculation) |
| Disk space (C:\) | `GetDiskFreeSpaceExA` |
| Battery (% + charging state) | `GetSystemPowerStatus` |

The UI refreshes every second with ANSI escape codes.

## OOP concepts demonstrated

- **Abstraction** — `SystemStat` is an abstract interface with pure virtual `fetchData()`, `display()` and `getName()`
- **Polymorphism** — `SystemMonitor` holds `SystemStat*` pointers and calls them uniformly
- **Inheritance** — `RAMMonitor`, `CPUMonitor`, `DiskMonitor`, `BatteryMonitor` each implement the interface in their own way
- **Composition** — `SystemMonitor` contains a vector of monitor pointers (has-a relationship)

## Why CPU usage needs two readings

`GetSystemTimes` returns cumulative tick counts since boot — idle, kernel, user. A single reading tells you nothing; you need **two readings 1 second apart** and compute the delta:

```
cpu_usage = (kernelDelta + userDelta - idleDelta) / (kernelDelta + userDelta) * 100
```

The first iteration of the program is a calibration pass.

## Build & run

Windows only (uses `windows.h`).

```bash
mkdir build && cd build
cmake ..
cmake --build .
./OSMonitor
```

Or open in CLion — `CMakeLists.txt` is auto-detected.

## Example output

```
=== System Monitor ===

  RAM:    9.34 / 16.00 GB (58%)
          Liber: 6.66 GB
          [###########.........]

  CPU:    12%
          [##..................]

  Disk C:\ 287.5 / 476.3 GB (60%)
          Liber: 188.8 GB

  Battery: 78% (pe baterie)

(refresh la 1s)
```

## Possible extensions

- Cross-platform support via `/proc` on Linux
- Logging to a CSV file with timestamps
- Alert when a resource exceeds a threshold (visual + sound)
- GPU usage via NVAPI or WMI
