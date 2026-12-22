#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LETT "abcdefgh"
#define NUMB "12345678"

enum Piece
{
    KING,
    BISHOP,
    QUEEN,
    ROOK,
    KNIGHT,
    PIECE_COUNT
};

static const char *piece_names[PIECE_COUNT] =
{
    "king",
    "bishop",
    "queen",
    "rook",
    "knight"
};

int king_f(int let, int ch)
{
    return abs(let) <= 1 && abs(ch) <= 1;
}

int rook_f(int let, int ch)
{
    return let == 0 || ch == 0;
}

int knight_f(int let, int ch)
{
    return (abs(let) == 1 && abs(ch) == 2) ||
           (abs(let) == 2 && abs(ch) == 1);
}

int bishop_f(int let, int ch)
{
    return abs(let) == abs(ch);
}

int queen_f(int let, int ch)
{
    return bishop_f(let, ch) || rook_f(let, ch);
}

int can_move(enum Piece piece, int let, int ch)
{
    switch (piece)
    {
        case KING:
            return king_f(let, ch);
        case BISHOP:
            return bishop_f(let, ch);
        case QUEEN:
            return queen_f(let, ch);
        case ROOK:
            return rook_f(let, ch);
        case KNIGHT:
            return knight_f(let, ch);
        case PIECE_COUNT:
            return 0;
    }

    return 0;
}

int find_piece(const char *name)
{
    for (int i = 0; i < PIECE_COUNT; ++i)
    {
        if (strcmp(name, piece_names[i]) == 0)
        {
            return i;
        }
    }

    return -1;
}

int square(const char *square, int *let, int *ch)
{
    if (strlen(square) != 2 ||
        strchr(LETT, square[0]) == NULL ||
        strchr(NUMB, square[1]) == NULL)
    {
        return 0;
    }

    *let = (int)(strchr(LETT, square[0]) - LETT);
    *ch = (int)(strchr(NUMB, square[1]) - NUMB);
    return 1;
}

int main(void)
{
    char a;
    char fig[8];
    char k1[4];
    char k2[4];
    int g[2];
    int h[2];

    printf("===== Chess =====\n");
    printf("Choose a piece (king, bishop, queen, rook, knight) and two squares.\n");

    while (1)
    {
        printf("Start (Y/n): ");
        if (scanf(" %c", &a) != 1) return 0;


        if (a == 'n' || a == 'N' || a == '0') return 0;


        printf("Input figure: ");
        if (scanf("%7s", fig) != 1)
        {
            return 0;
        }

        int selected_piece = find_piece(fig);
        if (selected_piece < 0)
        {
            printf("Unknown figure. Use king, bishop, queen, rook, or knight.\n");
            continue;
        }

        printf("Input K1: ");
        if (scanf("%3s", k1) != 1)
        {
            return 0;
        }

        printf("Input K2: ");
        if (scanf("%3s", k2) != 1)
        {
            return 0;
        }

        if (!square(k1, &g[0], &h[0]) ||
            !square(k2, &g[1], &h[1]))
        {
            printf("Invalid square. Use files a-h and ranks 1-8.\n");
            continue;
        }

        if (g[0] == g[1] && h[0] == h[1])
        {
            printf("The squares must be different.\n");
            continue;
        }

        int let = g[1] - g[0];
        int ch = h[1] - h[0];

        if (can_move((enum Piece)selected_piece, let, ch))
        {
            printf("YES: %s can move from %s to %s in one move.\n",
                   piece_names[selected_piece], k1, k2);
            continue;
        }

        printf("NO: %s cannot move from %s to %s in one move.\n",
               piece_names[selected_piece], k1, k2);
        printf("Other pieces that can move there:");

        int found = 0;
        for (int i = 0; i < PIECE_COUNT; i++)
        {
            if (i != selected_piece &&
                can_move((enum Piece)i, let, ch))
            {
                printf(" %s", piece_names[i]);
                found = 1;
            }
        }

        if (!found)
        {
            printf(" none");
        }
        printf("\n");
    }
}
