#define _FILE_OFFSET_BITS 64
#include <dirent.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#define PATH_LIMIT 1024
#define NAME_LIMIT 1024

typedef struct
{
    char Name[NAME_LIMIT];
    long long Bytes;
} FileInfo;

static int ReadLine(char Text[], size_t Capacity)
{
    size_t Length = 0;
    int TooLong = 0;
    int Symbol;

    while ((Symbol = getchar()) != '\n' && Symbol != EOF)
    {
        if (Length < Capacity - 1)
        {
            Text[Length++] = (char)Symbol;
        } else {
            TooLong = 1;
        }
    }
    Text[Length] = '\0';
    if (Length == 0 && Symbol == EOF)
    {
        return 0;
    }
    return TooLong ? -1 : 1;
}

static int ReadFiles(const char Folder[], FileInfo **Listing, size_t *Count)
{
    DIR *Directory = opendir(Folder);
    if (Directory == NULL)
    {
        printf ("Cannot open this directory.\n");
        return 0;
    }

    size_t Capacity = 0;
    size_t FolderLength = strlen(Folder);
    const char *Separator = Folder[FolderLength - 1] == '/' ? "" : "/";
#ifdef _WIN32
    if (Folder[FolderLength - 1] == '\\' || (FolderLength == 2 && Folder[1] == ':'))
    {
        Separator = "";
    }
#endif

    for (;;)
    {
        errno = 0;
        struct dirent *Entry = readdir(Directory);
        if (Entry == NULL)
        {
            int ReadError = errno;
            closedir(Directory);
#ifdef _WIN32
            if (ReadError == ENOENT)
            {
                ReadError = 0;
            }
#endif
            if (ReadError != 0)
            {
                printf ("Cannot read the rest of this directory.\n");
                return 0;
            }
            return 1;
        }

        char FullName[PATH_LIMIT + NAME_LIMIT];
        size_t NameLength = strlen((*Entry).d_name);
        if (NameLength >= NAME_LIMIT)
        {
            printf ("Skipped a file with a name that is too long.\n");
            continue;
        }
        snprintf(FullName, sizeof FullName, "%s%s%s", Folder, Separator, (*Entry).d_name);
#ifdef _WIN32
        struct _stat64 Info;
        int Status = _stat64(FullName, &Info);
#else
        struct stat Info;
        int Status = stat(FullName, &Info);
#endif
        if (Status != 0)
        {
            printf ("Cannot read file information: %s\n", (*Entry).d_name);
            continue;
        }
        if (!S_ISREG(Info.st_mode))
        {
            continue;
        }

        if (*Count == Capacity)
        {
            size_t NewCapacity = Capacity == 0 ? 16 : Capacity * 2;
            FileInfo *Larger = NULL;
            if (NewCapacity > Capacity && NewCapacity <= SIZE_MAX / sizeof **Listing)
            {
                Larger = realloc(*Listing, NewCapacity * sizeof **Listing);
            }
            if (Larger == NULL)
            {
                printf ("Not enough memory to list the files.\n");
                closedir(Directory);
                return 0;
            }
            *Listing = Larger;
            Capacity = NewCapacity;
        }
        strcpy((*Listing)[*Count].Name, (*Entry).d_name);
        (*Listing)[*Count].Bytes = Info.st_size;
        ++*Count;
    }
}

static int ComesAfter(long long Left, long long Right, int Ascending)
{
    return Ascending ? Left > Right : Left < Right;
}

static void SwapFiles(FileInfo *First, FileInfo *Second)
{
    FileInfo Saved = *First;
    *First = *Second;
    *Second = Saved;
}

static void SortBubble(FileInfo Files[], size_t Count, int Ascending)
{
    for (size_t End = Count; End > 1; End--)
    {
        int Swapped = 0;
        for (size_t Next = 1; Next < End; Next++)
        {
            if (ComesAfter(Files[Next - 1].Bytes, Files[Next].Bytes, Ascending))
            {
                SwapFiles(&Files[Next - 1], &Files[Next]);
                Swapped = 1;
            }
        }
        if (!Swapped)
        {
            break;
        }
    }
}

static void SortSelection(FileInfo Files[], size_t Count, int Ascending)
{
    for (size_t Position = 0; Position + 1 < Count; Position++)
    {
        size_t Best = Position;
        for (size_t Candidate = Position + 1; Candidate < Count; Candidate++)
        {
            if (ComesAfter(Files[Best].Bytes, Files[Candidate].Bytes, Ascending))
            {
                Best = Candidate;
            }
        }
        if (Best != Position)
        {
            SwapFiles(&Files[Position], &Files[Best]);
        }
    }
}

int main(void)
{
    char Folder[PATH_LIMIT];
    FileInfo *Original = NULL;
    size_t Count = 0;

    printf ("File Manager\n");
    printf ("Enter the directory path: ");
    fflush(stdout);
    int InputStatus = ReadLine(Folder, sizeof Folder);
    if (InputStatus <= 0 || Folder[0] == '\0')
    {
        if (InputStatus != 0)
        {
            printf ("Enter a nonempty directory path shorter than %d characters.\n", PATH_LIMIT);
        }
        return InputStatus != 0;
    }
    if (!ReadFiles(Folder, &Original, &Count))
    {
        free(Original);
        return 1;
    }
    if (Count == 0)
    {
        printf ("There are no files in this directory.\n");
        free(Original);
        return 0;
    }

    FileInfo *Sorted = malloc(Count * sizeof *Sorted);
    if (Sorted == NULL)
    {
        printf ("Not enough memory to sort the files.\n");
        free(Original);
        return 1;
    }

    for (;;)
    {
        char Choice[16];
        printf ("\n1 - Bubble sort (ascending)\n2 - Bubble sort (descending)\n");
        printf ("3 - Selection sort (ascending)\n4 - Selection sort (descending)\n0 - Exit\n");
        printf ("Choose a sorting method: ");
        fflush(stdout);
        InputStatus = ReadLine(Choice, sizeof Choice);
        if (InputStatus == 0 || (InputStatus == 1 && strcmp(Choice, "0") == 0))
        {
            break;
        }
        if (InputStatus < 0 || Choice[0] < '1' || Choice[0] > '4' || Choice[1] != '\0')
        {
            printf ("Choose a method from 1 to 4, or 0 to exit.\n");
            continue;
        }

        memcpy(Sorted, Original, Count * sizeof *Sorted);
        int Ascending = Choice[0] == '1' || Choice[0] == '3';
        clock_t Started = clock();
        if (Choice[0] <= '2')
        {
            SortBubble(Sorted, Count, Ascending);
        } else {
            SortSelection(Sorted, Count, Ascending);
        }
        clock_t Finished = clock();

        printf ("\nSorted files:\n");
        for (size_t Position = 0; Position < Count; Position++)
        {
            printf ("%s - %lld bytes\n", Sorted[Position].Name, Sorted[Position].Bytes);
        }
        if (Started == (clock_t)-1 || Finished == (clock_t)-1)
        {
            printf ("Sorting time is unavailable.\n");
        } else {
            printf ("Sorting time: %.6f seconds\n",
                    (double)(Finished - Started) / CLOCKS_PER_SEC);
        }
    }
    free(Sorted);
    free(Original);
    return 0;
}
