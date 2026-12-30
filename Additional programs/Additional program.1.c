
#include <stdio.h>
#include <time.h>

int main()
{
    int d, m, y;
    int cd, cm, cy;
    int days, months, years;
    int mdays[] = {31,28,31,30,31,30,
                   31,31,30,31,30,31};

    time_t t = time(NULL);
    struct tm *today = localtime(&t);

    cd = today->tm_mday;
    cm = today->tm_mon + 1;
    cy = today->tm_year + 1900;

    printf("Enter Date of Birth (DD MM YYYY): ");
    scanf("%d %d %d", &d, &m, &y);

    // Check leap year
    if ((y % 400 == 0) ||
        (y % 4 == 0 && y % 100 != 0))
        mdays[1] = 29;

    // Validate date
    if (y <= 0 || m < 1 || m > 12 ||
        d < 1 || d > mdays[m-1])
    {
        printf("Invalid Date of Birth");
        return 0;
    }

    // Check future date
    if (y > cy || (y == cy && m > cm) ||
        (y == cy && m == cm && d > cd))
    {
        printf("Date of Birth is in future");
        return 0;
    }

    years = cy - y;
    months = cm - m;
    days = cd - d;

    if (days < 0)
    {
        cm--;
        if (cm == 0)
        {
            cm = 12;
        }

        int prevMonth = cm - 1;

        if (prevMonth == 1 &&
            ((cy % 400 == 0) ||
             (cy % 4 == 0 && cy % 100 != 0)))
            mdays[1] = 29;
        else
            mdays[1] = 28;

        days += mdays[prevMonth];
        months--;
    }

    if (months < 0)
    {
        months += 12;
        years--;
    }

    printf("\nCurrent Date: %02d-%02d-%d", cd, cm, cy);
    printf("\nAge: %d Years %d Months %d Days",
           years, months, days);

    return 0;
}
