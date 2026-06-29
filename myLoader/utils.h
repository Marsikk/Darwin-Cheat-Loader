#pragma once
#include "isConnect.h"

// Replaces all occurrences of `search` with `replace` in `subject`.
string replaceAll(string subject, const string& search, const string& replace);

// Downloads text content from a URL using WinInet. Returns the response body.
string DownloadString(const string& URL);

// Finds a process by name and returns a handle with the requested access rights.
// Returns NULL if the process is not found.
HANDLE FindProcessByName(const char* processName, DWORD desiredAccess);

// Displays an error message, sleeps, then exits with code -1.
void FatalError(const char* message, DWORD sleepMs);
