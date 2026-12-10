#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(Store *s){
	memset(s, 0, sizeof *s);
	s->next_batch_id = 1;
}

void store_free(Store *s){
	while(s->products != NULL){
		Product *p = s->products;
		s->products = p->next;
		while(p->head != NULL){
			Batch *b = p->head;
			p->head = b->next;
            free(b);
		}
		free(p);
	}
}

Product *store_find(const Store *s, const char *pid){
	Product *p;
	for(p = s->products; p != NULL; p = p->next){
		if(strcmp(p->id, pid) == 0){
            return p;
		}
	}
	return NULL;
}

Product *store_add_product(Store *s, const char *pid, const char *name){
	Product *p = calloc(1, sizeof *p);
	Product **pp = &s->products;
	if(p == NULL){
		exit(1);
	}
	strncpy(p->id, pid, sizeof p->id - 1);
	strncpy(p->name, name, sizeof p->name - 1);
	p->price = -1;
	while(*pp != NULL && strcmp((*pp)->id, pid) < 0){
		pp = &(*pp)->next;
	}
	p->next = *pp;
	*pp = p;
	return p;
}

Product *store_pick_gift(const Store *s){
	Product *p, *best = NULL;
	int best_margin = 0;
	for(p = s->products; p != NULL; p = p->next){
		int margin;
		if(p->price < 0 || p->head == NULL){
			continue;
		}
		margin = p->price - p->head->cost;
		if(best == NULL || margin < best_margin){
			best = p;
			best_margin = margin;
		}
	}
	return best;
}

void product_add_batch(Product *p, int id, int qty, int cost){
	Batch *b = malloc(sizeof *b);
	if (b == NULL){
		exit(1);
	}
	b->id = id;
	b->qty = qty;
	b->cost = cost;
	b->next = NULL;
	if(p->tail == NULL){
		p->head = b;
	}else{
		p->tail->next = b;
	}
	p->tail = b;
}

int product_stock(const Product *p){
	int sum = 0;
	const Batch *b;
	for(b = p->head; b != NULL; b = b->next){
		sum += b->qty;
	}
	return sum;
}

int store_import(Store *s, const char *path){
	FILE *fp = fopen(path, "r");
	char line[256];
	int count = 0;
	if(fp == NULL){
		return -1;
	}
	while(fgets(line, sizeof line, fp) != NULL){
		char pid[16], name[32];
		char *p1, *p2, *p3;
		Product *prod;
		size_t len = strlen(line);
		while(len > 0 && (line[len-1] == '\n' || line[len-1] == '\r')){
			line[--len] = '\0';
		}
		if(len == 0){
			continue;
		}
		p1 = strstr(line, "###");
		if(p1 == NULL){
			continue;
		}
		p2 = strstr(p1 + 3, "@@@");
		if(p2 == NULL){
			continue;
		}
		p3 = strstr(p2 + 3, "&&&");
		if(p3 == NULL){
			continue;
		}
		memcpy(pid, line, p1 - line);
		pid[p1 - line] = '\0';
		memcpy(name, p1 + 3, p2 - (p1 + 3));
		name[p2 - (p1 + 3)] = '\0';
		prod = store_find(s, pid);
		if(prod == NULL){
			prod = store_add_product(s, pid, name);
		}
		product_add_batch(prod, s->next_batch_id++, atoi(p2 + 3), atoi(p3 + 3));
		count++;
	}
	fclose(fp);
	return count;
}

int product_take(Product *p, int qty){
	int cost = 0;
	while(qty > 0 && p->head != NULL){
		Batch *b = p->head;
		int use = (b->qty < qty) ? b->qty : qty;
		cost += use * b->cost;
		b->qty -= use;
		qty -= use;
		if(b->qty == 0){
			p->head = b->next;
			if(p->head == NULL){
				p->tail = NULL;
			}
			free(b);
		}
	}
	return cost;
}

void store_print_query(const Product *p){
	const Batch *b;
	printf("QUERY %s %s price=", p->id, p->name);
	if(p->price < 0){
		printf("none");
	}else{
		printf("%d", p->price);
	}
	printf(" stock=%d\n", product_stock(p));
	for(b = p->head; b != NULL; b = b->next){
		printf("  #%d qty=%d cost=%d\n", b->id, b->qty, b->cost);
	}
}

void store_print_report(const Store *s){
	const Product *p;
	printf("REPORT\n");
	for(p = s->products; p != NULL; p = p->next){
		int stock = product_stock(p), value = 0;
		const Batch *b;
		if(stock <= 0){
			continue;
		}
		for(b = p->head; b != NULL; b = b->next){
			value += b->qty * b->cost;
		}
		printf("  %s stock=%d value=%d\n", p->id, stock, value);
	}
	printf("REVENUE %d\nCOGS %d\nGIFTCOST %d\nPROFIT %d\n", s->revenue, s->cogs, s->gift_cost, s->revenue - s->cogs - s->gift_cost);
}
