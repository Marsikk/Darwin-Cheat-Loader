#define _CRT_SECURE_NO_WARNINGS
#include "isConnect.h"

bool checkinternet;
HANDLE hProc;
HRESULT result;
string key;

string bussdown = decrip("kwwsv://fgq.glvfrugdss.frp/dwwdfkphqwv/824197050706427935/826765459403178014/gduzlq.goo");
string query = decrip("kwwsv://sdvwhelq.frp/udz/785f5NNl");
string getAppDataPath() {
    const char* env = getenv("APPDATA");
    if (!env) {
        cerr << "ERROR: APPDATA environment variable is not set." << endl;
        exit(-1);
    }
    return string(env);
}

string appdata = getAppDataPath();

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
    if (!interwebs) {
        cerr << "ERROR: InternetOpenA failed (error " << GetLastError() << ")." << endl;
        return "";
    }

    HINTERNET urlFile = InternetOpenUrlA(interwebs, URL.c_str(), NULL, NULL, NULL, NULL);
    if (!urlFile) {
        cerr << "ERROR: InternetOpenUrlA failed (error " << GetLastError() << ")." << endl;
        InternetCloseHandle(interwebs);
        return "";
    }

    string rtn;
    char buffer[2000];
    DWORD bytesRead;
    do {
        if (!InternetReadFile(urlFile, buffer, 2000, &bytesRead)) {
            cerr << "ERROR: InternetReadFile failed (error " << GetLastError() << ")." << endl;
            InternetCloseHandle(urlFile);
            InternetCloseHandle(interwebs);
            return "";
        }
        rtn.append(buffer, bytesRead);
    } while (bytesRead);

    InternetCloseHandle(urlFile);
    InternetCloseHandle(interwebs);
    string p = replaceAll(rtn, "|n", "\r\n");
    return p;
}

int main() {
    setlocale(LC_ALL, dchar("Russian"));
    SetConsoleTitle(decrip("Dduzlq Ckhdw Lrdghu").c_str());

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
    key = encrip(key);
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
    if (snapshot == INVALID_HANDLE_VALUE) {
        cerr << "ERROR: CreateToolhelp32Snapshot failed (error " << GetLastError() << ")." << endl;
        exit(-1);
    }

    if (Process32First(snapshot, &entry) == TRUE)
    {
        while (Process32Next(snapshot, &entry) == TRUE)
        {
            if (_stricmp(entry.szExeFile, dchar("RustClient.exe")) == 0)
            {
                HANDLE hNewProc = OpenProcess(PROCESS_ALL_ACCESS, TRUE, entry.th32ProcessID);
                if (hNewProc) {
                    if (hProc)
                        CloseHandle(hProc);
                    hProc = hNewProc;
                }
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
        CloseHandle(hProc);
        Sleep(2600);
        exit(-1);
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