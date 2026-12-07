# OS Hardware Monitor

*[Română](README.ro.md)*

A Windows system monitor written in C++17 that reads live hardware metrics (RAM, CPU, disk, battery) using the Win32 API and refreshes a console dashboard every second.

## Monitored Metrics

| Resource | Win32 API Used |
|---|---|
| RAM | `GlobalMemoryStatusEx` |
| CPU | `GetSystemTimes` |
| Disk | `GetDiskFreeSpaceExA` |
| Battery | `GetSystemPowerStatus` |

## OOP Design

- `SystemStat`: abstract base interface declaring `fetchData()` and `display()`
- `RAMMonitor`, `CPUMonitor`, `DiskMonitor`, `BatteryMonitor`: concrete implementations
- `SystemMonitor`: holds a `vector<SystemStat*>` and updates/displays all monitors polymorphically

## Build & Run

Windows only (uses `windows.h`).

```bash
mkdir build
cd build
cmake ..
cmake --build .
./OSMonitor
```

Or open and run directly in CLion.

## Output

![OS Monitor](screenshots/os_monitor.png)
