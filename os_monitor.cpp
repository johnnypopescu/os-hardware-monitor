// OS Hardware Monitor - citeste stats reale de la Windows
// proiect OOP - mostenire dintr-o interfata comuna

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <windows.h>

// interfata comuna pt orice tip de monitor de sistem
class SystemStat {
public:
    virtual ~SystemStat() = default;

    // citeste datele de la OS
    virtual void fetchData() = 0;

    // afiseaza in consola
    virtual void display() const = 0;

    virtual std::string getName() const = 0;
};

// citeste RAM-ul folosind GlobalMemoryStatusEx
class RAMMonitor : public SystemStat {
private:
    double totalGB;
    double freeGB;
    double usedGB;
    int usagePercent;

public:
    RAMMonitor() : totalGB(0), freeGB(0), usedGB(0), usagePercent(0) {}

    void fetchData() override {
        MEMORYSTATUSEX memInfo;
        memInfo.dwLength = sizeof(MEMORYSTATUSEX);
        GlobalMemoryStatusEx(&memInfo);

        // de la bytes la GB
        totalGB = memInfo.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);
        freeGB  = memInfo.ullAvailPhys / (1024.0 * 1024.0 * 1024.0);
        usedGB  = totalGB - freeGB;
        usagePercent = (int)memInfo.dwMemoryLoad;
    }

    void display() const override {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "  RAM:    " << usedGB << " / " << totalGB << " GB ("
                  << usagePercent << "%)\n";
        std::cout << "          Liber: " << freeGB << " GB\n";

        // bara de progres simpla
        std::cout << "          [";
        int bars = usagePercent / 5;
        for (int i = 0; i < 20; i++) {
            std::cout << (i < bars ? '#' : '.');
        }
        std::cout << "]\n";
    }

    std::string getName() const override { return "RAM Monitor"; }

    int getUsagePercent() const { return usagePercent; }
};

// CPU - calculam folosind GetSystemTimes la 2 momente diferite
class CPUMonitor : public SystemStat {
private:
    int usagePercent;
    ULARGE_INTEGER lastIdle, lastKernel, lastUser;
    bool initialized;

    static ULARGE_INTEGER fileTimeToUInt(const FILETIME& ft) {
        ULARGE_INTEGER ul;
        ul.LowPart = ft.dwLowDateTime;
        ul.HighPart = ft.dwHighDateTime;
        return ul;
    }

public:
    CPUMonitor() : usagePercent(0), initialized(false) {
        lastIdle.QuadPart = 0;
        lastKernel.QuadPart = 0;
        lastUser.QuadPart = 0;
    }

    void fetchData() override {
        FILETIME idleTime, kernelTime, userTime;
        GetSystemTimes(&idleTime, &kernelTime, &userTime);

        ULARGE_INTEGER idle   = fileTimeToUInt(idleTime);
        ULARGE_INTEGER kernel = fileTimeToUInt(kernelTime);
        ULARGE_INTEGER user   = fileTimeToUInt(userTime);

        if (!initialized) {
            // prima citire - nu avem cu ce sa comparam
            lastIdle = idle;
            lastKernel = kernel;
            lastUser = user;
            initialized = true;
            usagePercent = 0;
            return;
        }

        // diferenta intre cele 2 citiri
        ULONGLONG idleDiff   = idle.QuadPart - lastIdle.QuadPart;
        ULONGLONG kernelDiff = kernel.QuadPart - lastKernel.QuadPart;
        ULONGLONG userDiff   = user.QuadPart - lastUser.QuadPart;

        ULONGLONG totalDiff = kernelDiff + userDiff;
        if (totalDiff > 0) {
            usagePercent = (int)((totalDiff - idleDiff) * 100 / totalDiff);
        }

        lastIdle = idle;
        lastKernel = kernel;
        lastUser = user;
    }

    void display() const override {
        std::cout << "  CPU:    " << usagePercent << "%\n";
        std::cout << "          [";
        int bars = usagePercent / 5;
        for (int i = 0; i < 20; i++) {
            std::cout << (i < bars ? '#' : '.');
        }
        std::cout << "]\n";
    }

    std::string getName() const override { return "CPU Monitor"; }

    int getUsagePercent() const { return usagePercent; }
};

// Disk - spatiu pe partitia C: cu GetDiskFreeSpaceExA
class DiskMonitor : public SystemStat {
private:
    std::string drive;
    double totalGB;
    double freeGB;
    double usedGB;
    int usagePercent;

public:
    DiskMonitor(const std::string& driveLetter = "C:\\")
        : drive(driveLetter), totalGB(0), freeGB(0), usedGB(0), usagePercent(0) {}

    void fetchData() override {
        ULARGE_INTEGER freeBytes, totalBytes, totalFree;
        if (GetDiskFreeSpaceExA(drive.c_str(), &freeBytes, &totalBytes, &totalFree)) {
            totalGB = totalBytes.QuadPart / (1024.0 * 1024.0 * 1024.0);
            freeGB  = freeBytes.QuadPart / (1024.0 * 1024.0 * 1024.0);
            usedGB  = totalGB - freeGB;
            usagePercent = (totalGB > 0) ? (int)(usedGB * 100 / totalGB) : 0;
        }
    }

    void display() const override {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "  Disk " << drive << " " << usedGB << " / " << totalGB << " GB ("
                  << usagePercent << "%)\n";
        std::cout << "          Liber: " << freeGB << " GB\n";
    }

    std::string getName() const override { return "Disk Monitor"; }
};

// baterie - functioneaza doar pe laptopuri, GetSystemPowerStatus
class BatteryMonitor : public SystemStat {
private:
    int percent;
    bool charging;
    bool onBattery;
    bool hasBattery;

public:
    BatteryMonitor() : percent(0), charging(false), onBattery(false), hasBattery(true) {}

    void fetchData() override {
        SYSTEM_POWER_STATUS status;
        if (GetSystemPowerStatus(&status)) {
            // 255 = fara baterie (PC desktop)
            if (status.BatteryLifePercent == 255) {
                hasBattery = false;
                return;
            }
            hasBattery = true;
            percent = status.BatteryLifePercent;
            charging  = (status.BatteryFlag & 8) != 0;
            onBattery = (status.ACLineStatus == 0);
        }
    }

    void display() const override {
        if (!hasBattery) {
            std::cout << "  Battery: nu exista (PC desktop)\n";
            return;
        }
        std::cout << "  Battery: " << percent << "%";
        if (charging) std::cout << " (incarca)";
        else if (onBattery) std::cout << " (pe baterie)";
        else std::cout << " (alimentare AC)";
        std::cout << "\n";
    }

    std::string getName() const override { return "Battery Monitor"; }

    bool isLow() const { return hasBattery && !charging && percent < 20; }
};

// containerul principal - tine toti monitorii si ii apeleaza polimorfic
class SystemMonitor {
private:
    std::vector<SystemStat*> monitors;

public:
    ~SystemMonitor() {
        for (SystemStat* m : monitors) delete m;
    }

    void add(SystemStat* m) {
        monitors.push_back(m);
    }

    void update() {
        for (SystemStat* m : monitors) m->fetchData();
    }

    void displayAll() const {
        for (const SystemStat* m : monitors) {
            m->display();
            std::cout << "\n";
        }
    }
};

void clearScreen() {
    // ANSI clear - functioneaza pe Win 10/11
    std::cout << "\033[2J\033[1;1H";
}

int main() {
    // activeaza ANSI escape codes in consola Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    SystemMonitor monitor;
    monitor.add(new RAMMonitor());
    monitor.add(new CPUMonitor());
    monitor.add(new DiskMonitor("C:\\"));
    monitor.add(new BatteryMonitor());

    std::cout << "OS Hardware Monitor - apasa Ctrl+C pt iesire\n";
    std::cout << "Prima citire CPU se calibreaza...\n\n";

    // prima citire pt CPU - dam o secunda ca sa avem 2 timestamp-uri
    monitor.update();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    while (true) {
        monitor.update();

        clearScreen();
        std::cout << "=== System Monitor ===\n\n";
        monitor.displayAll();
        std::cout << "(refresh la 1s)\n";

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
