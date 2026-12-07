# OS Hardware Monitor

*[English](README.md)*

Monitor pentru Windows scris in C++17. Citeste statistici reale (RAM, CPU, disk, baterie) folosind Win32 API si le afiseaza intr-o consola care se actualizeaza la 1 secunda.

## Ce monitorizeaza

| Resursa | API folosit |
|---|---|
| RAM | `GlobalMemoryStatusEx` |
| CPU | `GetSystemTimes` |
| Disk | `GetDiskFreeSpaceExA` |
| Baterie | `GetSystemPowerStatus` |

## Design OOP

- `SystemStat` interfata abstracta cu `fetchData()` si `display()`
- `RAMMonitor`, `CPUMonitor`, `DiskMonitor`, `BatteryMonitor` o implementeaza
- `SystemMonitor` tine un `vector<SystemStat*>` si le apeleaza polimorfic

## Build & run

Doar pe Windows (foloseste `windows.h`).

```
mkdir build
cd build
cmake ..
cmake --build .
./OSMonitor
```

Sau direct in CLion.

## Output

![OS Monitor](screenshots/os_monitor.png)
