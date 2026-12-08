#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory* dirPosition;
typedef struct directory {
    char name[20];
    dirPosition next;
    dirPosition subDir;
} directory;

typedef struct Stack* stackPosition;
typedef struct Stack {
    dirPosition dirLevel;
    stackPosition next;
} Stack;

int push(stackPosition, dirPosition);
dirPosition pop(stackPosition);
int md(dirPosition, char*);
int cd(stackPosition, dirPosition*, char*);
int cdBack(stackPosition, dirPosition*);
void dir(dirPosition, int);
void freeDir(dirPosition);

int push(stackPosition head, dirPosition current) {
    stackPosition newElement = (stackPosition)malloc(sizeof(Stack));
    if (newElement == NULL)
        return -1;

    newElement->dirLevel = current;
    newElement->next = head->next;
    head->next = newElement;
    return 0;
}

dirPosition pop(stackPosition head) {
    stackPosition temp = head->next;
    dirPosition prev;

    if (temp == NULL)
        return NULL;

    prev = temp->dirLevel;
    head->next = temp->next;
    free(temp);
    return prev;
}

int md(dirPosition current, char* name) {
    dirPosition newDir = (dirPosition)malloc(sizeof(directory));

    if (newDir == NULL)
        return -1;

    strcpy(newDir->name, name);
    newDir->subDir = NULL;
    newDir->next = NULL;

    if (current->subDir == NULL) {
        current->subDir = newDir;
    }
    else {
        dirPosition temp = current->subDir;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newDir;
    }

    return 0;
}

int cd(stackPosition head, dirPosition* current, char* name) {
    dirPosition temp = (*current)->subDir;

    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            if (push(head, *current) != 0)
                return -1;

            *current = temp;
            return 0;
        }
        temp = temp->next;
    }
    return 1;
}

int cdBack(stackPosition head, dirPosition* current) {
    dirPosition temp = pop(head);
    if (temp == NULL)
        return -1;

    *current = temp;
    return 0;
}

void dir(dirPosition current, int level) {
    dirPosition temp = current->subDir;
    int i;
    while (temp != NULL) {
        for (i = 0; i < level; i++)
            printf("   ");

        printf("%s\n", temp->name);
        dir(temp, level + 1);
        temp = temp->next;
    }
}

void freeDir(dirPosition current) {
    dirPosition temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        freeDir(temp->subDir);
        free(temp);
    }
}

int main() {
    dirPosition root = (dirPosition)malloc(sizeof(directory));
    dirPosition current;
    stackPosition head = (stackPosition)malloc(sizeof(Stack));

    int c;
    int result;
    char name[20];

    if (root == NULL || head == NULL) {
        printf("greska\n");
        free(root);
        free(head);
        return -1;
    }

    strcpy(root->name, "C:");
    root->subDir = NULL;
    root->next = NULL;
    head->next = NULL;
    current = root;

    do {
        printf("\ntrenutni direktorij: %s\n", current->name);

        printf("\n1 - md\n2 - cd dir\n3 - cd..\n4 - dir\n5 - izlaz");

        printf("\nodabir: ");
        scanf("%d", &c);

        switch (c)
        {
        case 1:
            printf("unesi ime direktorija: ");
            scanf("%19s", name);

            result = md(current, name);

            if (result != 0)
                printf("greska\n");
            break;
        

        case 2:
            printf("unesi ime direktorija: ");
            scanf("%19s", name);
            result = cd(head, &current, name);
            break;

        case 3:
            if (cdBack(head, &current) != 0)
                printf("vec si u pocetnom direktoriju\n");
            break;

        case 4:
            printf("\nsadrzaj direktorija %s:\n", current->name);
            dir(current, 0);
            break;

        case 5:
            printf("izlaz iz programa\n");
            break;

        default:
            printf("neispravan odabir\n");
        }

    } while (c != 5);

    while (head->next != NULL) {
        pop(head);
    }
    free(head);
    freeDir(root);

    return 0;
}
