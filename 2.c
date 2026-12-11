#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <time.h>
#include <locale.h>
#include <string.h>

#define WIDTH 80
void printWindow(char message[])
{
    char line[WIDTH + 1];
    int length = (int)strlen(message);
    int start = (WIDTH - length) / 2;

    if (length > WIDTH)
        length = WIDTH;

    for (int i = 0; i < WIDTH; i++)
        line[i] = '*';

    for (int i = 0; i < length; i++)
        line[start + i] = message[i];

    line[WIDTH] = '\0';

    printf("%s\n", line);
}

int daysInMonth(int month, int year)
{
    int days[] = { 31, 28, 31, 30, 31, 30,
                   31, 31, 30, 31, 30, 31 };

    if (month == 1 &&
        ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        return 29;

    return days[month];
}

int main()
{
    setlocale(LC_ALL, "RUS");

    time_t t;
    struct tm* mytime;

    char message[200];

    char* week[] = {
        "âîñêðåñåíüå", "ïîíåäåëüíèê", "âòîðíèê",
        "ñðåäà", "÷åòâåðã", "ïÿòíèöà", "ñóááîòà"
    };

    char* month[] = {
        "ÿíâàðÿ", "ôåâðàëÿ", "ìàðòà", "àïðåëÿ",
        "ìàÿ", "èþíÿ", "èþëÿ", "àâãóñòà",
        "ñåíòÿáðÿ", "îêòÿáðÿ", "íîÿáðÿ", "äåêàáðÿ"
    };

    char* roman[] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };

    t = time(NULL);
    mytime = localtime(&t);

    if (mytime == NULL)
    {
        printf("Îøèáêà ïîëó÷åíèÿ âðåìåíè!\n");
        return 1;
    }

    int day = mytime->tm_mday;
    int mon = mytime->tm_mon;
    int year = mytime->tm_year + 1900;

    sprintf(message, "Ñåãîäíÿ %s", week[mytime->tm_wday]);
    printWindow(message);

    sprintf(message, "Äàòà: %02d.%02d.%04d",
        day, mon + 1, year);
    printWindow(message);

    sprintf(message, "%d %s", day, month[mon]);
    printWindow(message);

    sprintf(message, "Ñåãîäíÿ %d-é äåíü ãîäà",
        mytime->tm_yday + 1);
    printWindow(message);

    time_t sunday = t;
    struct tm sundayTime = *mytime;

    int daysToSunday = (7 - mytime->tm_wday) % 7;

    sundayTime.tm_mday += daysToSunday;
    sundayTime.tm_hour = 0;
    sundayTime.tm_min = 0;
    sundayTime.tm_sec = 0;

    sunday = mktime(&sundayTime);

    if (sunday <= t)
    {
        sundayTime.tm_mday += 7;
        sunday = mktime(&sundayTime);
    }

    int hoursToSunday = (int)difftime(sunday, t) / 3600;

    sprintf(message, "Äî âîñêðåñåíüÿ %d äíåé è %d ÷àñîâ",
        hoursToSunday / 24, hoursToSunday % 24);
    printWindow(message);
    int currentMinutes = mytime->tm_hour * 60 + mytime->tm_min;
    int firstPair = 8 * 60 + 30;

    if (currentMinutes >= firstPair)
    {
        int passed = currentMinutes - firstPair;

        sprintf(message, "Ñ ïåðâîé ïàðû ïðîøëî %d ÷àñîâ è %d ìèíóò",
            passed / 60, passed % 60);
    }
    else
    {
        int remaining = firstPair - currentMinutes;

        sprintf(message, "Äî ïåðâîé ïàðû %d ÷àñîâ è %d ìèíóò",
            remaining / 60, remaining % 60);
    }

    printWindow(message);
    int monthsLeft = 11 - mon;
    int daysLeft = daysInMonth(mon, year) - day;

    sprintf(message, "Äî Íîâîãî ãîäà îñòàëîñü %d ìåñÿöåâ è %d äíåé",
        monthsLeft, daysLeft);
    printWindow(message);

    if (currentMinutes >= firstPair)
    {
        int passed = currentMinutes - firstPair;
        int remaining = 90 - passed % 90;

        sprintf(message, "Äî êîíöà ïàðû %d ìèíóò è %d ñåêóíä",
            remaining - 1, 60 - mytime->tm_sec);

        if (mytime->tm_sec == 0)
        {
            sprintf(message, "Äî êîíöà ïàðû %d ìèíóò è 0 ñåêóíä",
                remaining);
        }
        else
        {
            sprintf(message, "Äî êîíöà ïàðû %d ìèíóò è %d ñåêóíä",
                remaining - 1, 60 - mytime->tm_sec);
        }
    }
    else
    {
        sprintf(message, "Ïàðû åùå íå íà÷àëèñü");
    }

    printWindow(message);

    int endMonth = daysInMonth(mon, year) - day;
    int endYearMonths = 11 - mon;

    sprintf(message, "Äî êîíöà ìåñÿöà %d äíåé, äî êîíöà ãîäà %d ìåñÿöåâ",
        endMonth, endYearMonths);
    printWindow(message);
    sprintf(message, "Ìåñÿö %s, ãîä %d",
        roman[mon], year);
    printWindow(message);

    char* season;

    if (mon == 11 || mon == 0 || mon == 1)
        season = "Çèìà";
    else if (mon >= 2 && mon <= 4)
        season = "Âåñíà";
    else if (mon >= 5 && mon <= 7)
        season = "Ëåòî";
    else
        season = "Îñåíü";

    sprintf(message, "Âðåìÿ ãîäà: %s, ãîä %02d",
        season, year % 100);
    printWindow(message);

    int seasonDay = 0;

    if (mon == 11)
        seasonDay = day;
    else if (mon == 0)
        seasonDay = 31 + day;
    else if (mon == 1)
        seasonDay = 62 + day;
    else if (mon == 8)
        seasonDay = day;
    else if (mon == 9)
        seasonDay = 30 + day;
    else if (mon == 10)
        seasonDay = 61 + day;

    if (mon == 11 || mon == 0 || mon == 1)
    {
        sprintf(message, "Èäåò %d-é äåíü çèìû", seasonDay);
        printWindow(message);
    }
    else if (mon >= 8 && mon <= 10)
    {
        sprintf(message, "Èäåò %d-é äåíü îñåíè", seasonDay);
        printWindow(message);
    }

    sprintf(message, "Òåêóùåå âðåìÿ: %02d:%02d:%02d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    printWindow(message);

    return 0;
}
