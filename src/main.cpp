#include "Game2.h"
#include <windows.h>

int main()
{
    // 创建或打开一个命名互斥量
    HANDLE hMutex = CreateMutex(NULL, FALSE, "MyUniqueAppNameMutex");

    // 检查互斥量是否已存在
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        CloseHandle(hMutex);
        return 1;
    }

    Game2 game;
    game.Run();

    CloseHandle(hMutex);

    return 0;
}