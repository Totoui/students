#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef enum {
    PIECE_KING = 1,
    PIECE_QUEEN,
    PIECE_ROOK,
    PIECE_BISHOP,
    PIECE_KNIGHT
} Piece;

int parse_square(const char *s, int *col, int *row) {
    if (!s || !s[0] || !s[1] || s[2] != '\0') return 0;
    char c = (char)tolower((unsigned char)s[0]);
    char r = s[1];
    if (c < 'a' || c > 'h' || r < '1' || r > '8') return 0;
    *col = c - 'a' + 1;
    *row = r - '1' + 1;
    return 1;
}

int can_move(Piece p, int c1, int r1, int c2, int r2) {
    int dc = abs(c2 - c1);
    int dr = abs(r2 - r1);
    if (dc == 0 && dr == 0) return 0;

    switch (p) {
        case PIECE_KING:
            return dc <= 1 && dr <= 1;
        case PIECE_ROOK:
            return dc == 0 || dr == 0;
        case PIECE_BISHOP:
            return dc == dr;
        case PIECE_QUEEN:
            return (dc == 0 || dr == 0) || (dc == dr);
        case PIECE_KNIGHT:
            return (dc == 1 && dr == 2) || (dc == 2 && dr == 1);
        default:
            return 0;
    }
}

const char *piece_name(Piece p) {
    switch (p) {
        case PIECE_KING:   return "king";
        case PIECE_QUEEN:  return "queen";
        case PIECE_ROOK:   return "rook";
        case PIECE_BISHOP: return "bishop";
        case PIECE_KNIGHT: return "knight";
        default:           return "unknown";
    }
}

int main(void) {
    char s1[8], s2[8];
    int choice;

    printf("Enter K1 and K2 (e.g. e2 e4): ");
    if (scanf("%7s %7s", s1, s2) != 2) {
        printf("Input error.\n");
        return 1;
    }

    int c1, r1, c2, r2;
    if (!parse_square(s1, &c1, &r1) || !parse_square(s2, &c2, &r2)) {
        printf("Invalid square coordinates.\n");
        return 1;
    }

    if (c1 == c2 && r1 == r2) {
        printf("Squares must be different.\n");
        return 1;
    }

    printf("Choose piece (1 - king, 2 - queen, 3 - rook, 4 - bishop, 5 - knight): ");
    if (scanf("%d", &choice) != 1 || choice < PIECE_KING || choice > PIECE_KNIGHT) {
        printf("Invalid piece selection.\n");
        return 1;
    }

    Piece chosen = (Piece)choice;

    if (can_move(chosen, c1, r1, c2, r2)) {
        printf("Yes, %s can move from %s to %s in one move.\n", piece_name(chosen), s1, s2);
    } else {
        printf("No, %s cannot move from %s to %s in one move.\n", piece_name(chosen), s1, s2);
        printf("Other pieces that can make this move:");
        int any = 0;
        for (int p = PIECE_KING; p <= PIECE_KNIGHT; ++p) {
            if ((Piece)p == chosen) continue;
            if (can_move((Piece)p, c1, r1, c2, r2)) {
                printf("%s %s", any ? "," : "", piece_name((Piece)p));
                any = 1;
            }
        }
        if (!any) {
            printf(" none");
        }
        printf(".\n");
    }

    return 0;
}
