#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <wchar.h>
#include <locale.h>
#include <windows.h>

struct FileInfo
{
    wchar_t *name;       
    uint64_t size;      
};

void bubbleSort(struct FileInfo files[], size_t n, int ascending)
{
    if (n < 2)
        return;

    for (size_t i = 0; i < n - 1; i++)
    {
        for (size_t j = 0; j < n - i - 1; j++)
        {
            if (ascending && files[j].size > files[j + 1].size)
            {
                struct FileInfo temp = files[j];
                files[j] = files[j + 1];
                files[j + 1] = temp;
            }

            if (!ascending && files[j].size < files[j + 1].size)
            {
                struct FileInfo temp = files[j];
                files[j] = files[j + 1];
                files[j + 1] = temp;
            }
        }
    }
}

void selectionSort(struct FileInfo files[], size_t n, int ascending)
{
    if (n < 2)
        return;

    for (size_t i = 0; i < n - 1; i++)
    {
        size_t best = i;

        for (size_t j = i + 1; j < n; j++)
        {
            if (ascending && files[j].size < files[best].size)
            {
                best = j;
            }

            if (!ascending && files[j].size > files[best].size)
            {
                best = j;
            }
        }

        struct FileInfo temp = files[i];
        files[i] = files[best];
        files[best] = temp;
    }
}

int loadFiles(const wchar_t *path, struct FileInfo **files,
              size_t *count, size_t *capacity)
{
    for (size_t i = 0; i < *count; i++)
    {
        free((*files)[i].name);
    }

    *count = 0;

    wchar_t searchPath[4096];

    size_t pathLength = wcslen(path);

    if (pathLength + 2 >= 4096)
    {
        wprintf(L"Ошибка! Слишком длинный путь.\n");
        return 0;
    }

    wcscpy(searchPath, path);

    if (pathLength > 0 &&
        path[pathLength - 1] != L'\\' &&
        path[pathLength - 1] != L'/')
    {
        wcscat(searchPath, L"\\");
    }

    wcscat(searchPath, L"*");

    WIN32_FIND_DATAW findData;

    HANDLE hFind = FindFirstFileW(searchPath, &findData);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        wprintf(L"Ошибка! Указанная папка не найдена или недоступна.\n");
        return 0;
    }

    do
    {
        if (wcscmp(findData.cFileName, L".") == 0 ||
            wcscmp(findData.cFileName, L"..") == 0)
        {
            continue;
        }

        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            continue;
        }

        if (*count == *capacity)
        {
            size_t newCapacity = (*capacity == 0) ? 10 : *capacity * 2;

            struct FileInfo *temp = realloc(
                *files, newCapacity * sizeof(struct FileInfo)
            );

            if (temp == NULL)
            {
                wprintf(L"Ошибка выделения памяти!\n");
                FindClose(hFind);
                return 0;
            }

            *files = temp;
            *capacity = newCapacity;
        }

        size_t nameLength = wcslen(findData.cFileName);

        (*files)[*count].name = malloc(
            (nameLength + 1) * sizeof(wchar_t)
        );

        if ((*files)[*count].name == NULL)
        {
            wprintf(L"Ошибка выделения памяти!\n");
            FindClose(hFind);
            return 0;
        }

        wcscpy((*files)[*count].name, findData.cFileName);

        (*files)[*count].size =
            ((uint64_t)findData.nFileSizeHigh << 32) |
            findData.nFileSizeLow;

        (*count)++;

    } while (FindNextFileW(hFind, &findData));

    FindClose(hFind);

    return 1;
}

void showFiles(struct FileInfo files[], size_t count)
{
    if (count == 0)
    {
        wprintf(L"В папке нет файлов.\n");
        return;
    }

    wprintf(L"\n===== СПИСОК ФАЙЛОВ =====\n");

    for (size_t i = 0; i < count; i++)
    {
        wprintf(L"%llu. %ls — %llu байт\n",
                (unsigned long long)(i + 1),
                files[i].name,
                (unsigned long long)files[i].size);
    }
}

int main()
{
    setlocale(LC_ALL, "");
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    wchar_t path[4096];
    wprintf(L"Введите путь к папке: ");

    if (fgetws(path, 4096, stdin) == NULL)
    {
        return 0;
    }

    path[wcscspn(path, L"\r\n")] = L'\0';

    struct FileInfo *files = NULL;

    size_t count = 0;
    size_t capacity = 0;

    if (!loadFiles(path, &files, &count, &capacity))
    {
        free(files);
        return 0;
    }

    int choice;

    do
    {
        wprintf(L"\n===== ФАЙЛОВЫЙ МЕНЕДЖЕР =====\n");
        wprintf(L"1. Отсортировать и показать файлы\n");
        wprintf(L"2. Изменить путь к папке\n");
        wprintf(L"0. Выход\n");

        wprintf(L"Выберите действие: ");

        if (wscanf(L"%d", &choice) != 1)
        {
            wprintf(L"Ошибка ввода!\n");

            wint_t ch;
            while ((ch = getwchar()) != L'\n' && ch != WEOF)
            {
            }

            continue;
        }

        switch (choice)
        {
            case 1:
            {
                int method;
                int direction;

                wprintf(L"\nВыберите метод сортировки:\n");
                wprintf(L"1. Сортировка пузырьком\n");
                wprintf(L"2. Сортировка выбором\n");
                wprintf(L"Ваш выбор: ");

                if (wscanf(L"%d", &method) != 1)
                {
                    wprintf(L"Ошибка ввода!\n");
                    break;
                }

                if (method != 1 && method != 2)
                {
                    wprintf(L"Неверный метод сортировки!\n");
                    break;
                }

                wprintf(L"\nВыберите направление:\n");
                wprintf(L"1. По возрастанию размера\n");
                wprintf(L"2. По убыванию размера\n");
                wprintf(L"Ваш выбор: ");

                if (wscanf(L"%d", &direction) != 1)
                {
                    wprintf(L"Ошибка ввода!\n");
                    break;
                }

                if (direction != 1 && direction != 2)
                {
                    wprintf(L"Неверное направление сортировки!\n");
                    break;
                }

                int ascending = (direction == 1);

                LARGE_INTEGER start, finish, frequency;

                QueryPerformanceFrequency(&frequency);
                QueryPerformanceCounter(&start);

                if (method == 1)
                {
                    bubbleSort(files, count, ascending);
                }
                else
                {
                    selectionSort(files, count, ascending);
                }

                QueryPerformanceCounter(&finish);

                double duration =
                    (double)(finish.QuadPart - start.QuadPart)
                    * 1000000.0 / frequency.QuadPart;

                showFiles(files, count);

                wprintf(L"\nВремя сортировки: %.0f мкс\n", duration);

                break;
            }

            case 2:
            {

                wint_t ch;

                while ((ch = getwchar()) != L'\n' && ch != WEOF)
                {
                }

                wprintf(L"Введите новый путь к папке: ");

                if (fgetws(path, 4096, stdin) == NULL)
                {
                    break;
                }

                path[wcscspn(path, L"\r\n")] = L'\0';

                loadFiles(path, &files, &count, &capacity);

                break;
            }

            case 0:
            {
                wprintf(L"Работа программы завершена.\n");
                break;
            }

            default:
            {
                wprintf(L"Неверный номер операции!\n");
            }
        }

    } while (choice != 0);

    for (size_t i = 0; i < count; i++)
    {
        free(files[i].name);
    }

    free(files);

    return 0;
}