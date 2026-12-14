#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct stablo* stPos;
typedef struct stablo {
	int vrijednost;
	stPos lijevo;
	stPos desno;
} stablo;

typedef struct redCvor* redPos;
typedef struct redCvor {
	stPos element;
	redPos sljedeci;
} redCvor;

stPos stvoriCvor(int vrijednost) {
	stPos novi = (stPos)malloc(sizeof(stablo));
	if (!novi) {
		return NULL;
	}
	novi->vrijednost = vrijednost;
	novi->lijevo = NULL;
	novi->desno = NULL;
	return novi;
}

stPos unos(stPos korijen, int vrijednost) {
	if (korijen == NULL) {
		return stvoriCvor(vrijednost);
	}
	if (vrijednost < korijen->vrijednost) {
		korijen->lijevo = unos(korijen->lijevo, vrijednost);
	}
	else if (vrijednost > korijen->vrijednost) {
		korijen->desno = unos(korijen->desno, vrijednost);
	}
	else {
		printf("Element %d vec postoji u stablu.\n", vrijednost);
	}
	return korijen;
}

stPos nadjiMinimum(stPos korijen) {
	while (korijen != NULL && korijen->lijevo != NULL) {
		korijen = korijen->lijevo;
	}
	return korijen;
}

stPos pronadji(stPos korijen, int vrijednost) {
	if (korijen == NULL || korijen->vrijednost == vrijednost) {
		return korijen;
	}
	if (vrijednost < korijen->vrijednost) {
		return pronadji(korijen->lijevo, vrijednost);
	}
	return pronadji(korijen->desno, vrijednost);
}


stPos brisi(stPos korijen, int vrijednost) {
	if (korijen == NULL) {
		return NULL;
	}
	if (vrijednost < korijen->vrijednost) {
		korijen->lijevo = brisi(korijen->lijevo, vrijednost);
	}
	else if (vrijednost > korijen->vrijednost) {
		korijen->desno = brisi(korijen->desno, vrijednost);
	}
	else {
		if (korijen->lijevo == NULL) {
			stPos temp = korijen->desno;
			free(korijen);
			return temp;
		}
		if (korijen->desno == NULL) {
			stPos temp = korijen->lijevo;
			free(korijen);
			return temp;
		}
		stPos min = nadjiMinimum(korijen->desno);
		korijen->vrijednost = min->vrijednost;
		korijen->desno = brisi(korijen->desno, min->vrijednost);
	}
	return korijen;
}

void ispisInorder(stPos korijen) {
	if (korijen == NULL) {
		return;
	}
	ispisInorder(korijen->lijevo);
	printf("%d ", korijen->vrijednost);
	ispisInorder(korijen->desno);
}

void ispisPreorder(stPos korijen) {
	if (korijen == NULL) {
		return;
	}
	printf("%d ", korijen->vrijednost);
	ispisPreorder(korijen->lijevo);
	ispisPreorder(korijen->desno);
}

void ispisPostorder(stPos korijen) {
	if (korijen == NULL) {
		return;
	}
	ispisPostorder(korijen->lijevo);
	ispisPostorder(korijen->desno);
	printf("%d ", korijen->vrijednost);
}

int dodajURed(redPos* glava, redPos* rep, stPos element) {
	redPos novi = (redPos)malloc(sizeof(redCvor));
	if (!novi) {
		return -1;
	}
	novi->element = element;
	novi->sljedeci = NULL;
	if (*rep == NULL) {
		*glava = novi;
	}
	else {
		(*rep)->sljedeci = novi;
	}
	*rep = novi;
	return 0;
}

stPos skiniIzReda(redPos* glava, redPos* rep) {
	if (*glava == NULL) {
		return NULL;
	}
	redPos temp = *glava;
	stPos element = temp->element;
	*glava = temp->sljedeci;
	if (*glava == NULL) {
		*rep = NULL;
	}
	free(temp);
	return element;
}

void ispisLevelOrder(stPos korijen) {
	redPos glava = NULL;
	redPos rep = NULL;
	stPos trenutni = NULL;

	if (korijen == NULL) {
		return;
	}
	dodajURed(&glava, &rep, korijen);
	while (glava != NULL) {
		trenutni = skiniIzReda(&glava, &rep);
		printf("%d ", trenutni->vrijednost);
		if (trenutni->lijevo != NULL) {
			dodajURed(&glava, &rep, trenutni->lijevo);
		}
		if (trenutni->desno != NULL) {
			dodajURed(&glava, &rep, trenutni->desno);
		}
	}
}

void oslobodiStablo(stPos korijen) {
	if (korijen == NULL) {
		return;
	}
	oslobodiStablo(korijen->lijevo);
	oslobodiStablo(korijen->desno);
	free(korijen);
}

int main() {
	stPos korijen = NULL;
	stPos pronadjen = NULL;
	int odabir = 0;
	int vrijednost = 0;

	do {
		printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
		printf("1 - Unos elementa\n");
		printf("2 - Ispis inorder\n");
		printf("3 - Ispis preorder\n");
		printf("4 - Ispis postorder\n");
		printf("5 - Ispis level order\n");
		printf("6 - Brisanje elementa\n");
		printf("7 - Pronalazenje elementa\n");
		printf("0 - Izlaz\n");
		printf("Odabir: ");
		scanf("%d", &odabir);

		if (odabir == 1) {
			printf("Unesite vrijednost novog elementa: ");
			scanf("%d", &vrijednost);
			korijen = unos(korijen, vrijednost);
		}
		else if (odabir == 2) {
			printf("Inorder: ");
			ispisInorder(korijen);
			printf("\n");
		}
		else if (odabir == 3) {
			printf("Preorder: ");
			ispisPreorder(korijen);
			printf("\n");
		}
		else if (odabir == 4) {
			printf("Postorder: ");
			ispisPostorder(korijen);
			printf("\n");
		}
		else if (odabir == 5) {
			printf("Level order: ");
			ispisLevelOrder(korijen);
			printf("\n");
		}
		else if (odabir == 6) {
			printf("Unesite vrijednost za brisanje: ");
			scanf("%d", &vrijednost);
			korijen = brisi(korijen, vrijednost);
		}
		else if (odabir == 7) {
			printf("Unesite vrijednost za pretrazivanje: ");
			scanf("%d", &vrijednost);
			pronadjen = pronadji(korijen, vrijednost);
			if (pronadjen != NULL) {
				printf("Element %d postoji u stablu.\n", vrijednost);
			}
			else {
				printf("Element %d ne postoji u stablu.\n", vrijednost);
			}
		}
		else if (odabir == 0) {
			printf("Izlaz iz programa.\n");
		}
		else {
			printf("Neispravan odabir.\n");
		}
	} while (odabir != 0);

	oslobodiStablo(korijen);
	return 0;
}