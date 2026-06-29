#define _CRT_SECURE_NO_WARNINGS
#include "utils.h"

bool checkinternet;
HANDLE hProc;
HRESULT result;
string key;

string bussdown = decrip("kwwsv://fgq.glvfrugdss.frp/dwwdfkphqwv/824197050706427935/826765459403178014/gduzlq.goo");
string query = decrip("kwwsv://sdvwhelq.frp/udz/785f5NNl");
string appdata = getenv(dchar("APPDATA"));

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
        FatalError(dchar("\n\n Мы не смогли связаться с сервером. Проверьте соединение с интернетом"), 1500);

    }

    // Если все успешно просим авторизоваться
    cout << dchar("\n\n Введите ваш Ключ: ");
    cin >> key;
    encrip(key);
    system("cls");

    // Проверяем авторизацию пользователя
    cout << "\n\n Проверяем авторизацию с базы данных...";
    Sleep(1400);
    system("cls");

    if (decrip(key) != DownloadString(query)) {

        FatalError(dchar("\n\n Ваша лицензионный ключ не был обнаружен"), 2000);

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

    hProc = FindProcessByName(dchar("RustClient.exe"), PROCESS_ALL_ACCESS);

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

    return 0;
}