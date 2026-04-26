#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>

struct Client {
    int day, month, year;
    char name[50];
    int account;
    float cashless;
    float cash;
    float balance;
};


int inPeriod(struct Client c,
    int d1, int m1, int y1,
    int d2, int m2, int y2)
{
    if (c.year < y1 || c.year > y2) return 0;
    if (c.year == y1 && c.month < m1) return 0;
    if (c.year == y2 && c.month > m2) return 0;
    return 1;
}

float randomMoney() {
    return (float)(rand() % 500000) / 100.0f;
}

void randomName(char* name, int i) {
    sprintf_s(name, 50, "Client_%d", i + 1);
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    srand((unsigned)time(NULL));

    int n;
    int random;
    int cor = 1;

    while (cor == 1) {

        printf("Генерувати випадкові дані? (1 - так, 0 - ні): ");
        scanf_s("%d", &random);

        printf("Кількість клієнтів: ");
        scanf_s("%d", &n);

        struct Client* data =
            (struct Client*)malloc(n * sizeof(struct Client));

       
        if (random == 1) {

            for (int i = 0; i < n; i++) {

                data[i].day = rand() % 31 + 1;
                data[i].month = rand() % 12 + 1;
                data[i].year = 1900 + rand() % (2100 - 1900 + 1);

                randomName(data[i].name, i);

                data[i].account = rand() % 100000;
                data[i].cashless = randomMoney();
                data[i].cash = randomMoney();
                data[i].balance = randomMoney();
            }

        }
        else {

            for (int i = 0; i < n; i++) {
				int day = 1, month = 1, year = 1;
                printf("\nКлієнт %d:\n", i + 1);
                while (day == 1){
                    printf("День:");
                    scanf_s("%d", &data[i].day);
                    if (data[i].day < 1 || data[i].day > 31) {
                        printf("Невірний день. Спробуйте ще раз.\n");
                    }
                    else {
                        day = 0;
					}
                }
				while (month == 1) {
				printf("Місяць: ");
				scanf_s("%d", &data[i].month);
                if (data[i].month < 1 || data[i].month > 12) {
                    printf("Невірний місяць. Спробуйте ще раз.\n");
                }
                else {
                    month = 0;
                }
				
                }
                while (year == 1) {
                    printf("Рік: ");
                    scanf_s("%d", &data[i].year);
                    if (data[i].year < 1900 || data[i].year > 2100) {
                        printf("Невірний рік. Спробуйте ще раз.\n");
                    }
                    else {
                        year = 0;
					}
                }

                printf("Прізвище та ініціали: ");
                scanf_s(" %[^\n]", data[i].name, (unsigned)_countof(data[i].name));

                printf("№ рахунку: ");
                scanf_s("%d", &data[i].account);

                printf("Безготівкове: ");
                scanf_s("%f", &data[i].cashless);

                printf("Готівка: ");
                scanf_s("%f", &data[i].cash);

                printf("Залишок: ");
                scanf_s("%f", &data[i].balance);
            }
        }

     
        int d1, m1, y1, d2, m2, y2;

        printf("\nПочаткова дата (д м р): ");
        scanf_s("%d %d %d", &d1, &m1, &y1);

        printf("Кінцева дата (д м р): ");
        scanf_s("%d %d %d", &d2, &m2, &y2);

 
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {

                if (data[j].cashless < data[j + 1].cashless) {

                    struct Client temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }

        printf("\n===============================================\n");
        printf("Дата        | ПІБ                | Рахунок | Безготівк.\n");
        printf("===============================================\n");

        for (int i = 0; i < n; i++) {

            if (inPeriod(data[i], d1, m1, y1, d2, m2, y2)) {

                printf("%02d.%02d.%d | %-18s | %-7d | %.2f\n",
                    data[i].day,
                    data[i].month,
                    data[i].year,
                    data[i].name,
                    data[i].account,
                    data[i].cashless);
            }
        }

        printf("===============================================\n");

        free(data);

        printf("\nПовторити? (1 - так, 0 - ні): ");
        scanf_s("%d", &cor);
    }

    return 0;
}