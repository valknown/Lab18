#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <locale.h>

typedef struct {
    char name;
    float x;
    float y;
} Point;

void put_point(Point z);
float dist(Point z, Point w);
Point middle(Point z, Point w);
int quarter(Point z);
int task1(void);
int task2(void);
void put_centered(char* text);
void put_border(void);

int main(void) {
	setlocale(LC_CTYPE, "RUS");
    task1();
    task2();
    return 0;
}

int task1(void) {
    Point a, b, m;

    printf("Введите точку A: ");
    scanf(" %c %f %f", &a.name, &a.x, &a.y);
    printf("Введите точку B: ");
    scanf(" %c %f %f", &b.name, &b.x, &b.y);

    put_point(a);
    printf("\n");
    put_point(b);
    printf("\n");

    printf("Расстояние: %.2f\n", dist(a, b));

    m = middle(a, b);
    printf("Середина: ");
    put_point(m);
    printf("\n");

    printf("Точка A в четверти: %d\n", quarter(a));
    printf("Точка B в четверти: %d\n", quarter(b));
    printf("Точка M в четверти: %d\n", quarter(m));
    printf("\n");
    return 0;
}

int task2(void) {
    struct tm* mytime;
    time_t t;
    char buf[100];

    t = time(NULL);
    mytime = localtime(&t);

    put_border();

    sprintf(buf, "Московское время %02d:%02d:%02d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    put_centered(buf);

    sprintf(buf, "Сегодня %d-й день %d года",
        mytime->tm_yday + 1, mytime->tm_year + 1900);
    put_centered(buf);

    put_border();
    return 0;
}

void put_point(Point z) {
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
    return sqrt((z.x - w.x) * (z.x - w.x) + (z.y - w.y) * (z.y - w.y));
}

Point middle(Point z, Point w) {
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2;
    m.y = (z.y + w.y) / 2;
    return m;
}

int quarter(Point z) {
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}

void put_centered(char* text) {
    int len = strlen(text);
    int left = (80 - len) / 2;
    int right = 80 - len - left;
    int i;

    for (i = 0; i < left; i++)
        printf("*");
    printf("%s", text);
    for (i = 0; i < right; i++)
        printf("*");
    printf("\n");
}

void put_border(void) {
    int i;
    for (i = 0; i < 80; i++)
        printf("*");
    printf("\n");
}