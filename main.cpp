#include <windows.h>
#include <clocale>
#include "FineSystem.h"
#include "ConsoleUI.h"

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    FineSystem system;
    ConsoleUI ui(system);
    ui.run();

    return 0;
}