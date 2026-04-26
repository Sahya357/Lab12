#include <stdio.h>
#include <string.h>
#include<locale.h>    

struct Substance {
    char name[20];
    char type;
    float temp_min;
    float temp_max;
};
void sort(struct Substance arr[], int n) {
    int i, j;
    struct Substance temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1; j++) {

            
            if (strlen(arr[j].name) < strlen(arr[j + 1].name)) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }

        }
    }
}


const char* getTypeName(char type) {
    switch (type) {
    case 'M': return "Метал";
    case 'P': return "Сплав";
    case 'C': return "Сполука";
    default: return "Невідомо";
    }
}

int main() {

	setlocale(LC_ALL, "Ukrainian");
    int cor = 1;
    while (cor) {

        struct Substance data[] = {
            {"Zn", 'M', 0.8, 0.8},
            {"Pb-Au", 'P', 2.0, 7.3},
            {"NbC", 'C', 10.1, 10.5}
        };

        int n = 3;


        sort(data, n);


        printf("Температура переходу речовин в надпровідний стан\n\n");
        printf("Речовина\tТип\t\tТемпература\n");

        for (int i = 0; i < n; i++) {
            printf("%s\t\t%c (%s)\t%.1f-%.1f\n",
                data[i].name,
                data[i].type,
                getTypeName(data[i].type),
                data[i].temp_min,
                data[i].temp_max);
        }


        printf("\nТип речовини:\t");
        printf("M - метал\t");
        printf("P - сплав\t");
        printf("C - сполука\t");

        printf("\n\nБажаєте повторити? (1 - так, 0 - нi): ");
        scanf_s("%d", &cor);

    }
   
}