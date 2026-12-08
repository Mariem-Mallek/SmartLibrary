#include "library.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main(void)
{
    // Configuration de la console en UTF-8
    #ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    #endif

    // Lancement de l'application
    simulateLibrary();

    return 0;
}
