#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Article* PositionA;
typedef struct Receipt* PositionR;
typedef struct Article {
    char naziv[50];
    int quantity;
    double price;
    PositionA next;
} article;

typedef struct Receipt {
    char date[11];
    article articles;
    PositionR next;
} receipt;

int ucitaj(PositionR);
int insertA(PositionA, PositionA);
int insertR(PositionR, PositionR);
int upit(PositionR, char*, char*, char*);
int delete(PositionR);

int ucitaj(PositionR P) {
    FILE *fp, *f;
    char ime[100], naziv[50];
    int kol;
    double price;
    PositionR R;
    PositionA A;

    fp = fopen("racuni.txt", "r");
    if (fp == NULL)
        return -1;

    while (fscanf(fp, "%99s", ime) == 1) {
        f = fopen(ime, "r");
        if (f == NULL)
            continue;

        R = malloc(sizeof(receipt));
        if (R == NULL) {
            fclose(f);
            fclose(fp);
            return -1;
        }

        R->articles.next = NULL;
        R->next = NULL;

        if (fscanf(f, "%10s", R->date) != 1) {
            free(R);
            fclose(f);
            continue;
        }

        while (fscanf(f, " %49[^,], %d, %lf",
            naziv, &kol, &price) == 3) {

            A = malloc(sizeof(article));
            if (A == NULL) {
                fclose(f);
                fclose(fp);
                return -1;
            }

            strcpy(A->naziv, naziv);
            A->quantity = kol;
            A->price = price;
            A->next = NULL;

            insertA(&R->articles, A);
        }

        fclose(f);
        insertR(P, R);
    }

    fclose(fp);
    return 0;
}

int insertA(PositionA P, PositionA Q) {
    while (P->next != NULL &&
        strcmp(P->next->naziv, Q->naziv) < 0)
        P = P->next;

    Q->next = P->next;
    P->next = Q;

    return 0;
}

int insertR(PositionR P, PositionR Q) {
    while (P->next != NULL &&
        strcmp(P->next->date, Q->date) <= 0)
        P = P->next;

    Q->next = P->next;
    P->next = Q;

    return 0;
}

int upit(PositionR P, char* naziv, char* od, char* kraj) {
    PositionA A;
    double ukupno = 0;
    int kol = 0;

    while (P != NULL) {
        if (strcmp(P->date, od) >= 0 && strcmp(P->date, kraj) <= 0) {
            A = P->articles.next;
            while (A != NULL) {
                if (strcmp(A->naziv, naziv) == 0) {
                    ukupno += A->quantity * A->price;
                    kol += A->quantity;
                }
                A = A->next;
            }
        }
        P = P->next;
    }

    printf("ukupno potroseno: %.2f\n", ukupno);
    printf("ukupna kolicina: %d\n", kol);
    return 0;
}

int delete(PositionR P) {
    PositionR R;
    PositionA A;

    while (P->next != NULL) {
        R = P->next;
        P->next = R->next;

        while (R->articles.next != NULL) {
            A = R->articles.next;
            R->articles.next = A->next;
            free(A);
        }
        free(R);
    }
    return 0;
}

int main() {
    receipt head = {0};
    char naziv[50], od[11], doDatuma[11];

    if (ucitaj(&head) != 0)
        return -1;

    printf("unesite artikl: ");
    scanf(" %49[^\n]", naziv);

    printf("unesite poc datum: ");
    scanf("%10s", od);

    printf("unesite zavrsni datum: ");
    scanf("%10s", doDatuma);

    upit(head.next, naziv, od, doDatuma);
    delete(&head);

    return 0;
}