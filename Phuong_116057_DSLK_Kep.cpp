#include <stdio.h>
#include <stdlib.h>

typedef struct {
	char hoten[30];
	int masv;
	float d1, d2, d3;
} Data;

typedef struct tagNode {
	Data infor;
	struct tagNode *prev;
	struct tagNode *next;
} Node;

typedef struct {
	Node *pHead;
	Node *pTail;
	int spt;
} LList;

void initList(LList *L) {
	L->pHead = NULL;
	L->pTail = NULL;
	L->spt = 0;
}				

int emptyList(LList L) {
	return (L.spt == 0);
}

void insert_Head(LList *L, Data x) {
	Node *pp = (Node*)malloc(sizeof(Node));
	pp->infor = x;
	pp->prev = NULL;
	pp->next = NULL;
	if (emptyList(*L)) {
		L->pHead = pp;
		L->pTail = pp;
	} else {
		pp->next = L->pHead;
		L->pHead->prev = pp;
		L->pHead = pp;
	}
	L->spt++;
}	

void insert_Tail(LList *L, Data x) {
	Node *pp = (Node*)malloc(sizeof(Node));
	pp->infor = x;
	pp->prev = NULL;
	pp->next = NULL;
	if (emptyList(*L)) {
		L->pHead = pp;
		L->pTail = pp;
	} else {
		pp->prev = L->pTail;
		L->pTail->next = pp; 
		L->pTail = pp; 
	}
	L->spt++;
}

void insert_After(LList *L, int masv_truoc, Data x) {
	Node *q = L->pHead;
	while (q != NULL && q->infor.masv != masv_truoc) {
		q = q->next;
	}

	if (q == NULL) {
		printf("Khong tim thay sinh vien co ma %d de chen sau!\n", masv_truoc);
		return;
	}

	Node *pp = (Node*)malloc(sizeof(Node));
	pp->infor = x;

	pp->next = q->next; 
	pp->prev = q; 
	q->next = pp;

	if (q == L->pTail) {
		L->pTail = pp;
	} else { 
		pp->next->prev = pp;
	}
	L->spt++;
}

void search_SV(LList L, int masv) {
	Node *pp = L.pHead;
	while (pp != NULL) {
		if (pp->infor.masv == masv) {
			printf("\nTim thay sinh vien:\n");
			printf("Ten: %s, Ma: %d, Diem: %.2f, %.2f, %.2f\n",
				pp->infor.hoten, pp->infor.masv, pp->infor.d1, pp->infor.d2, pp->infor.d3);
			return;
		}
		pp = pp->next;
	}
	printf("Khong tim thay sinh vien co ma %d\n", masv);
}

void nhap(Data *x) {
	printf("Nhap ma sv (nhap <= 0 de huy): ");
	scanf("%d", &(x->masv));
	if (x->masv > 0) {
		printf("Nhap ho ten: ");
		scanf(" %[^\n]", x->hoten); 
		printf("Nhap diem mon 1: ");
		scanf("%f", &(x->d1));
		printf("Nhap diem mon 2: ");
		scanf("%f", &(x->d2));
		printf("Nhap diem mon 3: ");
		scanf("%f", &(x->d3));
	}
}

void in(Data x) {
	printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
		x.hoten, x.masv, x.d1, x.d2, x.d3);
}

void processList(LList L) {
	Node *pp = L.pHead;
	if (emptyList(L)) {
		printf("Danh sach rong!\n");
		return;
	}
	printf("\n--- DANH SACH SINH VIEN ---\n");
	while (pp != NULL) {
		in(pp->infor);
		pp = pp->next;
	}
	printf("---------------------------\n");
}

int main() {
	LList L;
	int kt = 0;
	Data x;
	int chon;
	int masv_truoc;
	int masv_tim;
	
	initList(&L);

	do {
		printf("\nChuong trinh lam viec voi DSLK kep SV\n");
		printf("1: Them nut vao dau danh sach");
		printf("\n2: Them nut vao cuoi danh sach");
		printf("\n3: Them nut vao sau mot nut khac trong danh sach");
		printf("\n4: Tim kiem sinh vien theo ma");
		printf("\n9: Duyet ds");
		printf("\n0: Thoat");
		printf("\nMoi ban chon: ");

		scanf("%d", &chon);

		switch (chon) {
			
	  		case 1:
				printf("Nhap thong tin sv can them:\n");
				nhap(&x);
				if (x.masv > 0)
					insert_Head(&L, x);
				break;
			case 2:
				printf("Nhap thong tin sv can them:\n");
				nhap(&x);
				if (x.masv > 0)
					insert_Tail(&L, x);
				break;
			case 3:
				printf("Nhap ma sinh vien can chen phia sau: ");
				scanf("%d", &masv_truoc);
				printf("Nhap thong tin sv moi:\n");
				nhap(&x);
				if (x.masv > 0)
					insert_After(&L, masv_truoc, x);
				break;	
			case 4:
				printf("Nhap ma sinh vien can tim: ");
				scanf("%d", &masv_tim);
				search_SV(L, masv_tim);
				break;
			case 9:
				processList(L);
				break;
			case 0:
				printf("Bye bye\n");
				kt = 1;
				break;
			default:
				printf("Chuc nang khong hop le!\n");
		}
	} while (kt == 0);

	return 0;
}


