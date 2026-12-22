#include <windows.h>
#include <stdio.h>

enum { MAX_FILES = 1000 };

typedef struct {
    wchar_t name[MAX_PATH];
    unsigned long long size;
} File;

static void print(const wchar_t *text)
{
    WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), text, lstrlenW(text), NULL, NULL);
}

static int read_line(wchar_t *text, DWORD capacity)
{
    DWORD length;
    if (!ReadConsoleW(GetStdHandle(STD_INPUT_HANDLE), text, capacity - 1, &length, NULL))
        return 0;
    text[length] = L'\0';
    text[wcscspn(text, L"\r\n")] = L'\0';
    return length < capacity - 1;
}

static int load_files(const wchar_t *pattern, File files[])
{
    WIN32_FIND_DATAW data;
    HANDLE search = FindFirstFileW(pattern, &data);
    if (search == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND ? 0 : -1;

    int count = 0;
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            continue;
        if (count == MAX_FILES) {
            FindClose(search);
            return -2;
        }
        File *file = &files[count++];
        lstrcpyW(file->name, data.cFileName);
        file->size = ((unsigned long long)data.nFileSizeHigh << 32) | data.nFileSizeLow;
    } while (FindNextFileW(search, &data));

    DWORD error = GetLastError();
    FindClose(search);
    return error == ERROR_NO_MORE_FILES ? count : -1;
}

static void selection_sort(File files[], int count, int descending)
{
    for (int i = 0; i < count; ++i) {
        int best = i;
        for (int j = i + 1; j < count; ++j) {
            if (descending ? files[j].size > files[best].size : files[j].size < files[best].size)
                best = j;
        }
        if (best != i) {
            File temp = files[i];
            files[i] = files[best];
            files[best] = temp;
        }
    }
}

int main(void)
{
    wchar_t path[MAX_PATH + 2];
    print(L"enter the path to the folder: ");
    if (!read_line(path, MAX_PATH) || path[0] == L'\0') {
        print(L"path is empty.\r\n");
        return 1;
    }
    size_t length = wcslen(path);
    if (wcschr(L"\\/:", path[length - 1]) == NULL)
        path[length++] = L'\\';
    path[length++] = L'*';
    path[length] = L'\0';

    static File files[MAX_FILES];
    int count = load_files(path, files);
    if (count < 0) {
        print(count == -2 ? L"there are more than 1000 files in the folder.\r\n"
                          : L"failed to load the file list.\r\n");
        return 1;
    }

    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    for (;;) {
        wchar_t choice[32], line[MAX_PATH + 40];
        print(L"\r\n1 - ascending, 2 - descending, 0 - exit\r\nYour choice: ");
        if (!read_line(choice, ARRAYSIZE(choice)) || wcscmp(choice, L"0") == 0)
            break;
        if (wcscmp(choice, L"1") != 0 && wcscmp(choice, L"2") != 0) {
            print(L"please enter 0, 1 or 2.\r\n");
            continue;
        }

        LARGE_INTEGER start, end;
        QueryPerformanceCounter(&start);
        selection_sort(files, count, choice[0] == L'2');
        QueryPerformanceCounter(&end);

        if (count == 0)
            print(L"there are no files in the folder.\r\n");
        for (int i = 0; i < count; ++i) {
            swprintf_s(line, ARRAYSIZE(line), L"%llu bytes  %ls\r\n", files[i].size, files[i].name);
            print(line);
        }
        swprintf_s(line, ARRAYSIZE(line), L"sort time: %.6f ms\r\n",
                   1000.0 * (end.QuadPart - start.QuadPart) / frequency.QuadPart);
        print(line);
    }
    return 0;
}
