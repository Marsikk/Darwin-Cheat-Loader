#define _CRT_SECURE_NO_WARNINGS
#include "isConnect.h"

bool checkinternet;
HANDLE hProc;
HRESULT result;
string key;

string GetEnvOrFail(const char* varName) {
    const char* val = getenv(varName);
    if (!val) {
        cout << "\n\n [-] Environment variable " << varName << " is not set.\n";
        exit(-1);
    }
    return string(val);
}

string bussdown;
string query;
string appdata;

string replaceAll(string subject, const string& search, const string& replace) {
    size_t pos = 0;
    while ((pos = subject.find(search, pos)) != string::npos) {
        subject.replace(pos, search.length(), replace);
        pos += replace.length();
    }
    return subject;
}
string DownloadString(string URL) {
    HINTERNET interwebs = InternetOpenA("Mozilla/5.0", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, NULL);
    HINTERNET urlFile;
    string rtn;
    if (interwebs) {
        urlFile = InternetOpenUrlA(interwebs, URL.c_str(), NULL, NULL, NULL, NULL);
        if (urlFile) {
            char buffer[2000];
            DWORD bytesRead;
            do {
                InternetReadFile(urlFile, buffer, 2000, &bytesRead);
                rtn.append(buffer, bytesRead);
                memset(buffer, 0, 2000);
            } while (bytesRead);
            InternetCloseHandle(interwebs);
            InternetCloseHandle(urlFile);
            string p = replaceAll(rtn, "|n", "\r\n");
            return p;
        }
    }
    InternetCloseHandle(interwebs);
    string p = replaceAll(rtn, "|n", "\r\n");
    return p;
}

int main() {
    setlocale(LC_ALL, dchar("Russian"));
    SetConsoleTitle(decrip("Dduzlq Ckhdw Lrdghu").c_str());

    appdata = GetEnvOrFail(dchar("APPDATA"));

    const char* envDll = getenv(dchar("DARWIN_DLL_URL"));
    const char* envKey = getenv(dchar("DARWIN_KEY_URL"));
    if (!envDll || !envKey) {
        cout << dchar("\n\n [-] DARWIN_DLL_URL and DARWIN_KEY_URL environment variables must be set.\n");
        exit(-1);
    }
    bussdown = string(envDll);
    query = string(envKey);

#ifdef DEBUG
    string test = encrip("");
    cout << test;
    _getch();
#endif


    Sleep(500);
    cout << dchar("\n\n Проверяем соединение с сервером...") << endl;
    Sleep(1200);
    system("cls");

    // Проверяем подключение к серверу
    checkinternet = InternetCheckConnection(decrip("kwwsv://jrrjoh.frp/").c_str(), FLAG_ICC_FORCE_CONNECTION, 0);
    if (!checkinternet) {
        cout << dchar("\n\n Мы не смогли связаться с сервером. Проверьте соединение с интернетом") << endl;
        Sleep(1500);
        exit(-1);
    }

    // Если все успешно просим авторизоваться
    cout << dchar("\n\n Введите ваш Ключ: ");
    cin >> key;
    if (key.empty() || key.length() > 256) {
        cout << dchar("\n\n [-] Invalid key length.\n");
        exit(-1);
    }
    encrip(key);
    system("cls");

    // Проверяем авторизацию пользователя
    cout << "\n\n Проверяем авторизацию с базы данных...";
    Sleep(1400);
    system("cls");

    if (decrip(key) != DownloadString(query)) {

        cout << dchar("\n\n Ваша лицензионный ключ не был обнаружен") << endl;
        Sleep(2000);
        exit(-1);

    }

    cout << dchar("\n\n Лицензия успешна активирована, Проверяем данные с сервера") << endl;
    Sleep(1300);

    // Скачиваем наш чит с сайта

    appdata += dchar("\\darwin.dll");
    DeleteUrlCacheEntry(bussdown.c_str());
    result = URLDownloadToFile(0, bussdown.c_str(), appdata.c_str(), 0, 0);
    if (result != S_OK) {
        cout << dchar("\n Не удалось соединиться с данными сервера \n");
        Sleep(2600);
        exit(-1);
    }

    // Инжектим чит в игру

    system("cls");
    cout << dchar("\n\n Данные успешно проверены, Проверяем процесс игры RustClient.exe");
    Sleep(1900);

    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);

    if (Process32First(snapshot, &entry) == TRUE)
    {
        while (Process32Next(snapshot, &entry) == TRUE)
        {
            if (_stricmp(entry.szExeFile, dchar("RustClient.exe")) == 0)
            {
                hProc = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, entry.th32ProcessID);
            }
        }
    }
    
    CloseHandle(snapshot);

    if (!hProc || hProc == 0) {
        system("cls");
        cout << dchar("\n\n [-] Нам не удалось получить процесс игры. Запустите игру!");
        Sleep(1900);
        exit(-1);
    }

    if (Inject(appdata.c_str(), hProc))
    {
        system("cls");
        cout << dchar("n\n [-] Инжект не удался. Обратитесь в техподдержку!");
    }

    system("cls");
    cout << dchar("\n\n [+] Чит успешно заинжектился, приятной вам игры!");
    Beep(500, 500);
    Beep(600, 600);
    Beep(700, 700);
    Sleep(1800);

    CloseHandle(hProc);
    return 0;
}