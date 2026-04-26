#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include <time.h>

struct DayTemp {
    int day;
    int month;
    float temp;
};


struct MonthAvg {
    int month;
    float avg;
};
float randomTemp() {
    return (float)(rand() % 4000) / 100.0f ;
}

int main() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    setlocale(LC_ALL, "Ukrainian");
    int n;
    int cor = 1;
	int random = 0;
    while (cor == 1) {
		printf("Ви хочете згенерувати випадкові дані? (1 - так, 0 - ні): ");
		scanf_s("%d", &random);
        if (random != 1 && random != 0) {
            random = 0;
        }

        int correct = 1;
        while (correct == 1) {
            printf("Введіть кількість днів яких хочете записати: ");
            scanf_s("%d", &n);
            if (n <= 0) {
                printf("Невірне введення. Введіть додатне ціле число.\n");
                correct = 1;

            }
            else if (n > 10 && random == 0) {
                printf("Ви впевнені? Це буде довго :(\n");
                scanf_s("%d", &n);
                correct = 0;
            }
            else {
                correct = 0;
            }
        }

        struct DayTemp* data = (struct DayTemp*)malloc(n * sizeof(struct DayTemp));

        switch (random) {
            case 1:
                for (int i = 0; i < n; i++) {
                    data[i].day = rand() % 31 + 1;
                    data[i].month = rand() % 12 + 1;
                    data[i].temp = randomTemp();
                }
				break;
			case 0:
            for (int i = 0; i < n; i++) {
				int corD = 1, corM = 1;
                SetConsoleTextAttribute(hConsole, 10);
                printf("Запис %d:\n", i + 1);
                SetConsoleTextAttribute(hConsole, 7);
                while (corD == 1) {
                    printf("День (1-31):\n");
                    scanf_s("%d", &data[i].day);
                    if (data[i].day < 1 || data[i].day > 31) {
                        printf("Невірне введення. Введіть число від 1 до 31.\n");
                        corD = 1;
                    }
                    else {
                        corD = 0;
                    }
				}
                while (corM == 1) {
                    printf("Міяць (1-12):\n");
                    scanf_s("%d", &data[i].month);
                    if (data[i].month < 1 || data[i].month > 12) {
                        printf("Невірне введення. Введіть число від 1 до 12.\n");
                        corM = 1;
                    }
                    else {
                        corM = 0;
                    }
                }
                printf("Температура:\n");
                scanf_s("%f", &data[i].temp);
            }
            break;
        }

        float sum[13] = { 0 };
        int count[13] = { 0 };


        for (int i = 0; i < n; i++) {
            int m = data[i].month;
            sum[m] += data[i].temp;
            count[m]++;
        }

        printf("\nВсі введені дані:\n");
        for (int i = 0; i < n; i++) {
			printf("День: %d, Місяць: %d, Температура: %.2f\n", 
                data[i].day,
                data[i].month,
                data[i].temp);
        }
        struct MonthAvg* result = (struct MonthAvg*)malloc(12 * sizeof(struct MonthAvg));
        int k = 0;

        for (int m = 1; m <= 12; m++) {
            if (count[m] > 0) {
                result[k].month = m;
                result[k].avg = sum[m] / count[m];
                k++;
            }
        }


        printf("\nМісяць\tСередня температура\n");
        for (int i = 0; i < k; i++) {
            printf("%d\t%.2f\n", result[i].month, result[i].avg);
        }


        float max = result[0].avg;
        int max_month = result[0].month;

        for (int i = 1; i < k; i++) {
            if (result[i].avg > max) {
                max = result[i].avg;
                max_month = result[i].month;
            }
        }

        const char* months[] = {
            "", "Січень", "Лютий", "Березень", "Квітень", "Травень",
            "Червень", "Липень", "Серпень", "Вересень",
            "Жовтень", "Листопад", "Грудень"
        };

        printf("\nНайтепліший місяць: %s (%.2f)\n", months[max_month], max);


        free(data);
        free(result);

		printf("\nБажаєте повторити? (1 - так, 0 - ні): ");
		scanf_s("%d", &cor);
       
    }
}