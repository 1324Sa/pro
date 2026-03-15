#include <iostream>
#include <fstream>
#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <shellapi.h>

#pragma comment(lib, "shell32.lib")

void exportToJSON() {
    HANDLE hProcessSnap;
    PROCESSENTRY32 pe32;
    hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hProcessSnap == INVALID_HANDLE_VALUE) return;
    pe32.dwSize = sizeof(PROCESSENTRY32);
    if (!Process32First(hProcessSnap, &pe32)) {
        CloseHandle(hProcessSnap);
        return;
    }
    std::ofstream jsonFile("data.json");
    jsonFile << "[\n";
    bool first = true;
    do {
        if (!first) jsonFile << ",\n";
        std::wstring ws(pe32.szExeFile);
        std::string processName(ws.begin(), ws.end());
        jsonFile << "  {\n";
        jsonFile << "    \"pid\": " << pe32.th32ProcessID << ",\n";
        jsonFile << "    \"name\": \"" << processName << "\",\n";
        jsonFile << "    \"threads\": " << pe32.cntThreads << "\n";
        jsonFile << "  }";
        first = false;
    } while (Process32Next(hProcessSnap, &pe32));
    jsonFile << "\n]";
    jsonFile.close();
    CloseHandle(hProcessSnap);
}

int main() {
    std::cout << "--- Sentinel EDR: Starting Core Engine ---" << std::endl;
    exportToJSON();
    std::cout << "✓ Initial system snapshot created." << std::endl;

    // فتح صفحة الـ HTML تلقائياً
    ShellExecuteA(NULL, "open", "dashboard.html", NULL, NULL, SW_SHOWNORMAL);

    while (true) {
        exportToJSON();
        std::cout << "[+] System Monitor Sync: data.json updated." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
    return 0;
}