#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

typedef struct
{
    char name;
    float x;
    float y;
} Point;

void put_point(Point z)
{
    printf("Точка %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    return sqrt(pow(w.x - z.x, 2) + pow(w.y - z.y, 2));
}

Point middle(Point z, Point w)
{
    Point m;

    m.name = 'M';
    m.x = (z.x + w.x) / 2;
    m.y = (z.y + w.y) / 2;

    return m;
}

void quadrant(Point z)
{
    if (z.x > 0 && z.y > 0)
        printf("Точка находится в первой четверти.\n");

    else if (z.x < 0 && z.y > 0)
        printf("Точка находится во второй четверти.\n");

    else if (z.x < 0 && z.y < 0)
        printf("Точка находится в третьей четверти.\n");

    else if (z.x > 0 && z.y < 0)
        printf("Точка находится в четвертой четверти.\n");

    else if (z.x == 0 && z.y == 0)
        printf("Точка находится в начале координат.\n");

    else if (z.x == 0)
        printf("Точка находится на оси Y.\n");

    else
        printf("Точка находится на оси X.\n");
}

int main()
{
    setlocale(LC_ALL, "RUS");

    Point A, B, M;

    printf("Введите координаты точки A:\n");

    A.name = 'A';

    printf("x = ");
    scanf("%f", &A.x);

    printf("y = ");
    scanf("%f", &A.y);
    printf("\nВведите координаты точки B:\n");

    B.name = 'B';

    printf("x = ");
    scanf("%f", &B.x);

    printf("y = ");
    scanf("%f", &B.y);
    printf("\nВведенные точки:\n");
    put_point(A);
    put_point(B);

    printf("\nРасстояние между точками A и B: %.2f\n",
        dist(A, B));

    M = middle(A, B);

    printf("\nСередина отрезка AB:\n");
    put_point(M);
    printf("\nРасположение точки A:\n");
    quadrant(A);

    printf("\nРасположение точки B:\n");
    quadrant(B);

    printf("\nРасположение средней точки M:\n");
    quadrant(M);

    return 0;
}
