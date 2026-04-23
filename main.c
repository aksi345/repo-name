#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct {
    char name[50];
    double price;
    int id;
} Product;

typedef struct {
    char address[100];
    int productId;
} Order;
typedef struct {
    int id;
    double rate;
    int hours;
    double salary;
} Worker;

void zad1();
void zad2();
void zad3();
void zad4();
void zad5();
void zad6();
void zad7();

int max(int a, int b) { return (a > b) ? a : b; }
int min(int a, int b) { return (a < b) ? a : b; }

int main() {
    int izbor;
    do {
        printf("\nIzberi zadacha (1-7, 0 za krai): ");
        scanf("%d", &izbor);

        switch(izbor) {
            case 1: zad1(); break;
            case 2: zad2(); break;
            case 3: zad3(); break;
            case 4: zad4(); break;
            case 5: zad5(); break;
            case 6: zad6(); break;
            case 7: zad7(); break;
            case 0: printf("Kray na programata.\n"); break;
            default: printf("Nevaliden izbor!\n");
        }
    } while(izbor != 0);

    return 0;
}

void zad1() {
    int guests;
    printf("1zad.Vuvedete danni:");
    scanf("%d", &guests);

    char item[20];

    int chairs = 0, tables = 0;
    int cupsSets = 0, dishesSets = 0;

    double sum = 0;

    while (1) {
        scanf("%s", item);
        if (strcmp(item, "PARTY!") == 0) break;

        if (strcmp(item, "Chair") == 0) {
            chairs++;
            sum += 13.99;
        }
        else if (strcmp(item, "Table") == 0) {
            tables++;
            sum += 42.00;
        }
        else if (strcmp(item, "Cups") == 0) {
            cupsSets++;
            sum += 5.98;
        }
        else if (strcmp(item, "Dishes") == 0) {
            dishesSets++;
            sum += 21.02;
        }
    }

    int neededTables = (guests + 7) / 8;
    int neededChairs = guests;
    int neededSets = (guests + 5) / 6;

    printf("%.2lf\n", sum);

    if (neededTables > tables)
        printf("%d Table\n", neededTables - tables);

    if (neededChairs > chairs)
        printf("%d Chairs\n", neededChairs - chairs);

    if (neededSets > dishesSets)
        printf("%d Dishes\n", neededSets - dishesSets);

    if (neededSets > cupsSets)
        printf("%d Cups\n", neededSets - cupsSets);
}

void zad2() {
    Product products[100];
    Order waiting[100];

    int pCount = 0, wCount = 0;

    char command[20];

    printf("\n2zad.Sistema za poruchki \n");

    while (1) {
        printf("\nVuvedi komanda (Product / Order / END): ");
        scanf("%s", command);

        if (strcmp(command, "END") == 0) {
            printf("Kray na zadacha 2.\n");
            break;
        }

        if (strcmp(command, "Product") == 0) {
            Product p;

            printf("Ime na produkt: ");
            scanf("%s", p.name);

            printf("Cena: ");
            scanf("%lf", &p.price);

            printf("ID: ");
            scanf("%d", &p.id);

            products[pCount++] = p;

            for (int i = 0; i < wCount; ) {
                if (waiting[i].productId == p.id) {
                    printf("Client %s ordered %s\n",
                           waiting[i].address, p.name);

                    for (int j = i; j < wCount - 1; j++)
                        waiting[j] = waiting[j + 1];

                    wCount--;
                } else {
                    i++;
                }
            }
        }

        else if (strcmp(command, "Order") == 0) {
            Order o;

            printf("Adres: ");
            scanf("%s", o.address);

            printf("Product ID: ");
            scanf("%d", &o.productId);

            int found = 0;

            for (int i = 0; i < pCount; i++) {
                if (products[i].id == o.productId) {
                    printf("Client %s ordered %s\n",
                           o.address, products[i].name);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Produkt nqma, chakane...\n");
                waiting[wCount++] = o;
            }
        }

        else {
            printf("Nevalidna komanda!\n");
        }
    }
}
void zad3() {
    printf("3zad: Obrabotka na fail input.txt\n");

    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.bin", "wb");

    if (!fin || !fout) {
        printf("Greshka fail!\n");
        return;
    }

    char words[100][51];
    int count = 0;
    char word[51];

    printf("Chetene na dumi...\n");

    if (fscanf(fin, "%50s", word) != 1) {
        printf("Prazhen fail!\n");
        fclose(fin);
        fclose(fout);
        return;
    }

    strcpy(words[count++], word);

    while (fscanf(fin, "%50s", word) == 1) {

        char last = words[count - 1][strlen(words[count - 1]) - 1];

        if (word[0] == last && count < 100) {
            strcpy(words[count++], word);
        }
    }

    for (int i = 0; i < count; i++) {
        fwrite(words[i], 1, strlen(words[i]), fout);
        fwrite(" ", 1, 1, fout);
    }

    fclose(fin);
    fclose(fout);

    printf("Sadarjanie na output.bin:\n");

    fout = fopen("output.bin", "rb");

    if (!fout) return;

    char ch;
    while (fread(&ch, 1, 1, fout))
        printf("%c", ch);

    fclose(fout);
}
void zad4() {
    printf("4zad: Kodirane na fail\n");

    char filename[50];
    int key;

    printf("Vuvedi ime na faila: ");
    scanf("%s", filename);

    printf("Vuvedi key (2-10): ");
    scanf("%d", &key);

    FILE *fin = fopen(filename, "r");
    FILE *fout = fopen("encoded.txt", "w");

    if (!fin || !fout) {
        printf("Greshka fail!\n");
        return;
    }

    printf("Kodirane...\n");

    int ch;   // важно: int, НЕ char

    while ((ch = fgetc(fin)) != EOF) {
        fputc(ch + key, fout);
    }

    fclose(fin);
    fclose(fout);

    printf("Gotovo! zapisan e encoded.txt\n");
}
void zad5() {
    printf("5zad: Igra Besenica\n");

    char word[] = "concatenation";
    int len = strlen(word);

    char guessed[50] = {0};
    int attempts = 0;
    int maxAttempts = len + 2;

    printf("Poznai dumata (%d bukvi)\n", len);

    while (1) {
        int done = 1;

        printf("\nDuma: ");
        for (int i = 0; i < len; i++) {
            if (guessed[i]) printf("%c ", word[i]);
            else { printf("_ "); done = 0; }
        }

        printf("\nOpiti: %d / %d\n", attempts, maxAttempts);

        if (done) {
            printf("Pobeda!\n");
            break;
        }

        if (attempts >= maxAttempts) {
            printf("Zagubi! Dumata beshe: %s\n", word);
            return;
        }

        char letter;
        printf("Vuvedi bukva: ");
        scanf(" %c", &letter);

        attempts++;

        int found = 0;
        for (int i = 0; i < len; i++) {
            if (word[i] == letter) {
                guessed[i] = 1;
                found = 1;
            }
        }

        if (!found)
            printf("Greshna bukva!\n");
    }
}

int isAnagram(char *a, char *b) {
    int count[256] = {0};

    if (strlen(a) != strlen(b))
        return 0;

    for (int i = 0; a[i]; i++) {
        count[(unsigned char)a[i]]++;
        count[(unsigned char)b[i]]--;
    }

    for (int i = 0; i < 256; i++)
        if (count[i] != 0)
            return 0;

    return 1;
}

void zad6() {
    printf("6zad: Anagram proverka\n");

    char a[100], b[100];

    printf("Vuvedi purva duma: ");
    scanf("%s", a);

    printf("Vuvedi vtora duma: ");
    scanf("%s", b);

    if (isAnagram(a, b))
        printf("1 (Anagram)\n");
    else
        printf("0 (Ne e anagram)\n");
}

void zad7() {
    printf("7zad: Sistema za sluzhiteli\n");
    FILE *f = fopen("workers.bin", "ab+");
    if (!f) {
        printf("Greshka fail!\n");
        return;
    }
    int choice;
    do {
        printf("\nMenu:\n");
        printf("1 - Dobavi rabotnik\n");
        printf("2 - Pokaji rabotnici\n");
        printf("0 - Exit\n");
        printf("Izbor: ");
        scanf("%d", &choice);
        if (choice == 1) {
            Worker w;
            printf("ID: ");
            scanf("%d", &w.id);
            printf("Chasova stavka: ");
            scanf("%lf", &w.rate);
            printf("Chasove: ");
            scanf("%d", &w.hours);
            double base = w.rate * min(w.hours, 40);
            double overtime = 0;
            if (w.hours > 40)
                overtime = (w.hours - 40) * w.rate * 1.5;
            w.salary = (base + overtime) * 0.9635;
            fwrite(&w, sizeof(Worker), 1, f);
            printf("Zapisan!\n");
        }
        else if (choice == 2) {
            rewind(f);
            Worker w;
            printf("\nSpisuk:\n");
            while (fread(&w, sizeof(Worker), 1, f))
                printf("ID: %d Zaplata: %.2lf\n", w.id, w.salary);
        }
    } while (choice != 0);
    fclose(f);
    printf("Krai na programata.\n");
}