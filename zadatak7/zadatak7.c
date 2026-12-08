#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory* dirPosition;
typedef struct directory {
	char name[50];
	dirPosition next;
	dirPosition subDirPos;
} Directory;

typedef struct Stack* stackPos;
typedef struct Stack {
	dirPosition dirLevel;
	stackPos next;
} stack;

int Push(dirPosition d, stackPos s) {
	stackPos q = (stackPos)malloc(sizeof(stack));
	if (!q) return -1;
	q->dirLevel = d;
	q->next = s->next;
	s->next = q;
	return 0;
}
int Pop(stackPos s) {
	stackPos q = s->next;
	if (!q) return -1;
	s->next = q->next;
	free(q);
	return 0;
}
dirPosition findDir(dirPosition cur, char* name) {
	for (cur = cur->subDirPos; cur; cur = cur->next)
		if (strcmp(cur->name, name) == 0) return cur;
	return NULL;
}

int md(dirPosition cur, char* name) {
	dirPosition n;
	if (findDir(cur, name)) return 1;
	n = (dirPosition)malloc(sizeof(Directory));
	if (!n) return -1;
	strcpy(n->name, name);
	n->subDirPos = NULL;
	n->next = cur->subDirPos;
	cur->subDirPos = n;
	return 0;
}

int printDir(dirPosition current) {
	dirPosition p = current->subDirPos;
	if (!p) printf("Direktorij je prazan.\n");
	for (; p; p = p->next) printf("   %s\n", p->name);
	return 0;
}

int freeDir(dirPosition d) {
	if (!d) return 0;
	freeDir(d->subDirPos);
	freeDir(d->next);
	free(d);
	return 0;
}

int main(void) {
	Directory head = { "root", NULL, NULL };
	stack headS = { NULL, NULL };
	char name[50];
	int c, r;
	dirPosition d;

	if (Push(&head, &headS)) return 1;

	do {
		printf("\n[%s] 1-md 2-cd dir 3-cd.. 4-dir 5-izlaz: ", headS.next->dirLevel->name);
		if (scanf("%d", &c) != 1) break;

		switch (c) {
		case 1:
		case 2:
			printf("Naziv: ");
			if (scanf("%49s", name) != 1) { c = 5; break; }
			if (c == 1) {
				r = md(headS.next->dirLevel, name);
				if (r == 1) printf("Direktorij vec postoji.\n");
				else if (r == -1) printf("Greska pri alokaciji!\n");
			}
			else {
				d = findDir(headS.next->dirLevel, name);
				if (!d) printf("Direktorij ne postoji.\n");
				else if (Push(d, &headS)) printf("Greska pri alokaciji!\n");
			}
			break;
		case 3:
			if (headS.next->next) Pop(&headS);
			else printf("Vec ste u korijenu.\n");
			break;
		case 4:
			printDir(headS.next->dirLevel);
			break;
		case 5:
			break;
		default:
			printf("Nepoznata opcija.\n");
		}
	} while (c != 5);

	while (headS.next) Pop(&headS);
	freeDir(head.subDirPos);
	return 0;
}