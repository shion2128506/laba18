#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define WIDTH 80
#define BOX 10

struct point {
    float x;
    float y;
    char  name;
};
typedef struct point Point;

void task1();
void put_point(Point z);
float dist(Point z, Point w);
Point middle(Point z, Point w);

void task2();
void print_centered_box(const char* text);
const char* weekday_name(int wday);
const char* month_name(int mon);
const char* season_name(int mon);
const char* month_roman(int mon);

int main()
{
    setlocale(LC_ALL, "RUS");
    task1();
    task2();
    return 0;
}

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    float dx = z.x - w.x;
    float dy = z.y - w.y;
    return (float)sqrt(dx * dx + dy * dy);
}

Point middle(Point z, Point w)
{
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

void task1()
{
    Point a, b, c;
    float d;

    printf("\n=== ЗАДАНИЕ 1. Точки на плоскости ===\n");

    a = (Point){ 1.0f, 2.0f, 'A' };
    b.name = 'B'; b.x = 5.0f; b.y = -3.0f;

    printf("Демонстрация:\n");
    put_point(a); printf("\n");
    put_point(b); printf("\n");

    printf("Расстояние между A и B: %.4f\n", dist(a, b));
    c = middle(a, b);
    printf("Середина: "); put_point(c); printf("\n");

    printf("\nВведите первую точку (name x y) > ");
    scanf(" %c %f %f", &a.name, &a.x, &a.y);
    printf("Введите вторую точку  (name x y) > ");
    scanf(" %c %f %f", &b.name, &b.x, &b.y);

    printf("\nТочка 1: "); put_point(a); printf("\n");
    printf("Точка 2: "); put_point(b); printf("\n");
    d = dist(a, b);
    printf("Расстояние = %.4f\n", d);
    c = middle(a, b);
    printf("Середина отрезка: "); put_point(c); printf("\n");
}

const char* weekday_name(int wday)
{
    static const char* names[7] = {
        "воскресенье", "понедельник", "вторник", "среда",
        "четверг", "пятница", "суббота"
    };
    return names[wday % 7];
}

const char* month_name(int mon)
{
    static const char* names[12] = {
        "январь", "февраль", "март", "апрель", "май", "июнь",
        "июль", "август", "сентябрь", "октябрь", "ноябрь", "декабрь"
    };
    return names[mon % 12];
}

const char* month_roman(int mon)
{
    static const char* names[12] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };
    return names[mon % 12];
}

const char* season_name(int mon)
{
    if (mon == 11 || mon <= 1) return "зима";
    if (mon <= 4) return "весна";
    if (mon <= 7) return "лето";
    return "осень";
}

void print_centered_box(const char* text)
{
    char line[WIDTH + 1];
    int len = (int)strlen(text);
    int left, i;

    if (len > WIDTH - 4) len = WIDTH - 4;
    left = (WIDTH - len) / 2;

    for (i = 0; i < WIDTH; i++) line[i] = ' ';
    line[WIDTH] = '\0';

    for (i = 0; i < len; i++)
        line[left + i] = text[i];

    printf("*%s*\n", line);
}

void task2()
{
    struct tm* mytime;
    time_t t;
    char buf[256];

    printf("\n=== ЗАДАНИЕ 2. Текущее время ===\n");

    t = time(NULL);
    mytime = localtime(&t);

    if (mytime == NULL) { puts("error"); return; }

    {
        int i;
        for (i = 0; i < WIDTH + 2; i++) putchar('*');
        putchar('\n');
    }

    sprintf(buf, "Текущее время: %02d:%02d:%02d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    print_centered_box(buf);

    sprintf(buf, "День недели: %s", weekday_name(mytime->tm_wday));
    print_centered_box(buf);

    sprintf(buf, "Дата: %02d.%02d.%04d",
        mytime->tm_mday, mytime->tm_mon + 1, mytime->tm_year + 1900);
    print_centered_box(buf);

    sprintf(buf, "%d %s", mytime->tm_mday, month_name(mytime->tm_mon));
    print_centered_box(buf);

    sprintf(buf, "Сегодня %d-й день %d года",
        mytime->tm_yday + 1, mytime->tm_year + 1900);
    print_centered_box(buf);

    {
        int days_to_sun = (7 - mytime->tm_wday) % 7;
        if (days_to_sun == 0) days_to_sun = 7; 
        int hours_left = 24 - mytime->tm_hour;
        sprintf(buf, "До воскресенья %d дн. и %d ч.", days_to_sun, hours_left);
        print_centered_box(buf);
    }

    {
        int cur_min = mytime->tm_hour * 60 + mytime->tm_min;
        int start_min = 8 * 60 + 30;
        int passed = cur_min - start_min;
        if (passed < 0) passed = 0;
        sprintf(buf, "С первой пары прошло %d ч %d мин",
            passed / 60, passed % 60);
        print_centered_box(buf);
    }

    {
        int cur_month = mytime->tm_mon;      
        int cur_day = mytime->tm_mday;
        int months_left = 12 - (cur_month + 1);
        int days_in_cur = 31;             
        int days_left = days_in_cur - cur_day;
        sprintf(buf, "До Нового года осталось %d мес. и %d дн.",
            months_left, days_left);
        print_centered_box(buf);
    }

    {
        int cur_sec = mytime->tm_hour * 3600 + mytime->tm_min * 60 + mytime->tm_sec;
        int end_sec = 8 * 3600 + 30 * 60 + 90 * 60;
        int left = end_sec - cur_sec;
        if (left < 0) left = 0;
        sprintf(buf, "До конца пары %d мин %d сек", left / 60, left % 60);
        print_centered_box(buf);
    }

    {
        int days_in_month[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
        int d_left = days_in_month[mytime->tm_mon] - mytime->tm_mday;
        int m_left = 11 - mytime->tm_mon;
        sprintf(buf, "До конца месяца %d дн., до конца года %d мес.",
            d_left, m_left);
        print_centered_box(buf);
    }

    sprintf(buf, "%s %d", month_roman(mytime->tm_mon), mytime->tm_year + 1900);
    print_centered_box(buf);

    sprintf(buf, "%s, %02d", season_name(mytime->tm_mon),
        (mytime->tm_year + 1900) % 100);
    print_centered_box(buf);

    {
        const char* s = season_name(mytime->tm_mon);
        int day_in_season = 0;
        int mon = mytime->tm_mon;
        if (mon == 11) day_in_season = 31 + mytime->tm_mday;      
        else if (mon == 0) day_in_season = mytime->tm_mday;      
        else if (mon == 1) day_in_season = 31 + mytime->tm_mday;  
        else if (mon == 2) day_in_season = 59 + mytime->tm_mday;   
        else if (mon == 3) day_in_season = 90 + mytime->tm_mday;  
        else if (mon == 4) day_in_season = 120 + mytime->tm_mday; 
        else if (mon == 5) day_in_season = 151 + mytime->tm_mday; 
        else if (mon == 6) day_in_season = 181 + mytime->tm_mday; 
        else if (mon == 7) day_in_season = 212 + mytime->tm_mday;  
        else if (mon == 8) day_in_season = 243 + mytime->tm_mday; 
        else if (mon == 9) day_in_season = 273 + mytime->tm_mday;  
        else if (mon == 10) day_in_season = 304 + mytime->tm_mday; 

        sprintf(buf, "Идёт %d-й день %s", mytime->tm_mday, s);
        print_centered_box(buf);
    }
    {
        int i;
        for (i = 0; i < WIDTH + 2; i++) putchar('*');
        putchar('\n');
    }
}