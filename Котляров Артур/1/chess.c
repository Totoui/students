#include <stdio.h>
#include <stdlib.h>
#include <locale.h>


int color(int x1, int y1, int x2, int y2) {
    if ( (x1 + y1) % 2 == (x2 + y2) % 2) {
        return 1;
    } else {
        return 0;
    }
}

int rook(int x1, int y1, int x2, int y2) {
    if ((x1 == x2) || (y1 == y2)) {
        return 1;
    } else {
        return 0;
    }
}

int bishop(int x1, int y1, int x2, int y2) {
        if (abs(x2 - x1) == abs(y2 - y1)) {
            return 1;
        } else {
            return 0;
        }
}

int king(int x1, int y1, int x2, int y2) {
    if (abs(x2-x1) < 2 && abs(y2-y1) < 2) {
        return 1;
    } else {
        return 0;
    }
}

int queen(int x1, int y1, int x2, int y2) {
    if ((rook(x1,y1,x2,y2)) || (bishop(x1,y1,x2,y2)) ) {
        return 1;
    } else {
        return 0;
    }
}

int knight(int x1, int y1, int x2, int y2) {
    if ((abs(x2-x1) == 2 && abs(y2-y1) == 1) || ((abs(x2-x1) == 1) && abs(y2-y1) == 2)) {
        return 1;
    } else {
        return 0;
    }
}

int main() {

    int ans;
    printf("Vibirite figuru: 1 - bishop, 2 - knight, 3 - rook, 4 - queen, 5 - king\n");
    if (scanf("%d", &ans) != 1 || (ans != 1 && ans != 2 && ans != 3 && ans != 4 && ans != 5)) {
        printf("Neverniy simvol\n");
        return 0;
    }

    const char* names[] = {"bishop", "knight", "rook", "queen", "king"};

    int x1, y1, x2, y2;
    printf("vv koordinati (X1 Y1) and (X2 Y2) ot 1 do 8 (primer: 1 2 3 4): \n");
    if (scanf("%d %d %d %d", &x1,&y1,&x2,&y2) != 4 ) {
        printf("oshibka, nedostatchno chisel!");
        return 1;
    } else if (
        (x1 < 1 || x1 > 8) || (x2 < 1 || x2 > 8) || (y1 < 1 || y1 > 8) || (y2 < 1 || y2 > 8)) {
        printf("takih kletok net!");
        return 1;
    } else if ((x1 == x2) && (y1 == y2)){
        printf("eto odna and ta je kletka!");
        return 1;
    }

    if (color(x1,y1,x2,y2)) {
        printf("odnogo cveta.\n");
    } else {
        printf("raznogo.\n");
    }

    int (*moves[])(int, int, int, int) = {bishop, knight, rook, queen, king};

    printf("%s - ", names[ans-1]);
    printf("%s\n", moves[ans-1](x1, y1, x2, y2) ? "Da, mojet" : "Net, ne mojet");

    for (int i = 0; i < 5; i++) {
        if (moves[i](x1, y1, x2, y2) == 1) {
            if (i == ans - 1) {
                continue;
            }
            printf("%s - mojet\n", names[i]);
        }
    }

    return 0;
}
