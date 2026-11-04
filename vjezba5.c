#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct stack* poz;
typedef struct stack {
	int br;
	poz next;

}stack;

int push(int, poz);
int pop(poz);

int main() {
	stack head;
	head.br = 0;
	head.next = NULL;

	char buf[20] = {0};

	FILE* f;
	f = fopen("pod.txt", "r");

	if (f == NULL) {
		printf("Greska: otvaranje datoteke nije uspjelo\n");
		return 1;
	}

	fgets(buf, sizeof(buf), f);
	fclose(f);

	int i = 0;
	while (buf[i] != '\0') {
		
		if (buf[i] == ' ' || buf[i] == '\n') {
			i++;
			continue;
		}

		if (isdigit(buf[i])) {
			int broj = 0;
			
			while (isdigit(buf[i])) {
				broj = broj * 10 + (buf[i] - '0');
				i++;
			}
			push(broj, &head);
		}
		else if (buf[i] == '+' || buf[i] == '-' || buf[i] == '*' || buf[i] == '/') {
			
			int b = head.next->br;
			pop(&head);

			int a = head.next->br;
			pop(&head);

			int result = 0;
			if (buf[i] == '+') result = a + b;
			else if (buf[i] == '-') result = a - b;
			else if (buf[i] == '*') result = a * b;
			else if (buf[i] == '/') result = a / b;

			push(result, &head);
			
			i++; 
		}
		else {
			i++; 
		}
	}

	printf("Rezultat: %d\n", head.next->br);

	return 0;
}

int push(int x ,poz head){
	poz new=malloc(sizeof(stack));

	if(new==NULL){
		printf("Greska u alokaciji");
		return 1;
	}
	
	new->br=x;
	new->next=head->next;
	head->next=new;
	return 0;
}

int pop(poz head){
	if(head->next!=NULL){
		poz temp=head->next;
		head->next=temp->next;
		free(temp);
		return 0;
	}

	printf("Greska: nema se sta popat");
	return 0;
}