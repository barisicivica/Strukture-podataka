#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl* PozA;
typedef struct Artikl {
	char naziv[50];
	int kol;
	double cijena;
	PozA next;
} Artikl;

typedef struct Racun* PozR;
typedef struct Racun {
	char datum[11];
	Artikl art;
	PozR next;
} Racun;

int validDatum(char* s, char* out) {
	int dani[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int y, m, d, n;
	if (strcspn(s, "\r\n") != 10)
		return 0;
	if (sscanf(s, "%4d-%2d-%2d%n", &y, &m, &d, &n) != 3 || n != 10 || y < 1 || m < 1 || m > 12)
		return 0;
	if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) dani[1] = 29;
	if (d < 1 || d > dani[m - 1]) return 0;
	sprintf(out, "%04d-%02d-%02d", y, m, d);
	return 1;
}
int insertArtikl(PozA q, char* naziv, int kol, double cijena) {
	PozA n = (PozA)malloc(sizeof(Artikl));
	if (!n) return -1;
	strcpy(n->naziv, naziv);
	n->kol = kol;
	n->cijena = cijena;
	while (q->next && strcmp(q->next->naziv, naziv) < 0) q = q->next;
	n->next = q->next;
	q->next = n;
	return 0;
}

int brisiArtikle(PozA h) {
	PozA t;
	while (h->next) { t = h->next; h->next = t->next; free(t); }
	return 0;
}
int citajRacun(char* ime, PozR head) {
	FILE* f = fopen(ime, "r");
	char line[200], naziv[50], c;
	int kol, err = 0;
	double cijena;
	PozR r, q = head;

	if (!f) return -1;
	r = (PozR)calloc(1, sizeof(Racun));
	if (!r) { fclose(f); return -1; }

	if (!fgets(line, sizeof(line), f) || !validDatum(line, r->datum)) err = 1;
	while (!err && fgets(line, sizeof(line), f)) {
		if (sscanf(line, " %49[^,], %d, %lf", naziv, &kol, &cijena) == 3 && kol > 0 && cijena >= 0)
			err = insertArtikl(&r->art, naziv, kol, cijena);
		else if (sscanf(line, " %c", &c) == 1) err = 1;
	}
	fclose(f);

	if (err) { brisiArtikle(&r->art); free(r); return -1; }
	while (q->next && strcmp(q->next->datum, r->datum) <= 0) q = q->next;
	r->next = q->next;
	q->next = r;
	return 0;
}

int ispis(PozR p) {
	PozA a;
	for (p = p->next; p; p = p->next) {
		printf("%s\n", p->datum);
		for (a = p->art.next; a; a = a->next)
			printf("   %s, %d, %.2f\n", a->naziv, a->kol, a->cijena);
	}
	return 0;
}

int brisiSve(PozR h) {
	PozR t;
	while (h->next) { t = h->next; h->next = t->next; brisiArtikle(&t->art); free(t); }
	return 0;
}

int main(void) {
	Racun head = { "", { "", 0, 0, NULL }, NULL };
	FILE* f = fopen("racuni.txt", "r");
	char ime[100], naz[50], od[11], dd[11], s1[32], s2[32];
	PozR r;
	PozA a;
	double suma;
	int kol;

	if (!f) { printf("Ne mogu otvoriti racuni.txt!\n"); return 1; }
	while (fscanf(f, "%99s", ime) == 1)
		if (citajRacun(ime, &head)) printf("Greska u datoteci %s\n", ime);
	fclose(f);

	ispis(&head);

	while (1) {
		printf("\nArtikl ili kraj: ");
		if (scanf(" %49[^\n]", naz) != 1 || strcmp(naz, "kraj") == 0) break;
		printf("Od (YYYY-MM-DD) Do (YYYY-MM-DD): ");
		if (scanf("%31s %31s", s1, s2) != 2) break;
		if (!validDatum(s1, od) || !validDatum(s2, dd) || strcmp(od, dd) > 0) {
			printf("Pogresan datum!\n");
			continue;
		}

		suma = 0; kol = 0;
		for (r = head.next; r; r = r->next)
			if (strcmp(r->datum, od) >= 0 && strcmp(r->datum, dd) <= 0)
				for (a = r->art.next; a && strcmp(a->naziv, naz) <= 0; a = a->next)
					if (strcmp(a->naziv, naz) == 0) { suma += a->kol * a->cijena; kol += a->kol; }

		if (kol == 0) printf("Artikl nije kupljen u tom razdoblju.\n");
		else printf("Potroseno: %.2f, kolicina: %d\n", suma, kol);
	}

	brisiSve(&head);
	return 0;
}
