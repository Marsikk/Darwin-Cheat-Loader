#include "utils.h"

string replaceAll(string subject, const string& search, const string& replace) {
    size_t pos = 0;
    while ((pos = subject.find(search, pos)) != string::npos) {
        subject.replace(pos, search.length(), replace);
        pos += replace.length();
    }
    return subject;
}

string DownloadString(const string& URL) {
    HINTERNET interwebs = InternetOpenA("Mozilla/5.0", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, NULL);
    string rtn;
    if (interwebs) {
        HINTERNET urlFile = InternetOpenUrlA(interwebs, URL.c_str(), NULL, NULL, NULL, NULL);
        if (urlFile) {
            char buffer[2000];
            DWORD bytesRead;
            do {
                InternetReadFile(urlFile, buffer, 2000, &bytesRead);
                rtn.append(buffer, bytesRead);
                memset(buffer, 0, 2000);
            } while (bytesRead);
            InternetCloseHandle(urlFile);
        }
        InternetCloseHandle(interwebs);
    }
    return replaceAll(rtn, "|n", "\r\n");
}

HANDLE FindProcessByName(const char* processName, DWORD desiredAccess) {
    HANDLE hProc = NULL;
    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
    if (snapshot == INVALID_HANDLE_VALUE)
        return NULL;

    if (Process32First(snapshot, &entry) == TRUE) {
        while (Process32Next(snapshot, &entry) == TRUE) {
            if (_stricmp(entry.szExeFile, processName) == 0) {
                hProc = OpenProcess(desiredAccess, TRUE, entry.th32ProcessID);
                break;
            }
        }
    }

    CloseHandle(snapshot);
    return hProc;
}

void FatalError(const char* message, DWORD sleepMs) {
    cout << message << endl;
    Sleep(sleepMs);
    exit(-1);
}
