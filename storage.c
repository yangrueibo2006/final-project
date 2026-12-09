#include <stdio.h>
#include <string.h>
#include "storage.h"

int storage_save(const Store *s, const char *path){
	FILE *fp = fopen(path, "w");
	const Product *p;
	const Batch *b;
	int pc = 0, bc = 0;
	if(fp == NULL){
		return -1;
	}
	for(p = s->products; p != NULL; p = p->next){
		pc++;
		for(b = p->head; b != NULL; b = b->next){
			bc++;
		}
	}
	fprintf(fp, "NEXT_BATCH %d\n", s->next_batch_id);
	fprintf(fp, "PRODUCTS %d\n", pc);
	for(p = s->products; p != NULL; p = p->next){
		fprintf(fp, "%s %d\n%s\n", p->id, p->price, p->name);
	}
	fprintf(fp, "PROMO %d\n", s->has_promo ? 1 : 0);
	if(s->has_promo){
		fprintf(fp, "%s %d %s %d\n", s->promo.a, s->promo.n, s->promo.b, s->promo.p);
	}
	fprintf(fp, "TOTALS %d %d %d\n", s->revenue, s->cogs, s->gift_cost);
	fprintf(fp, "BATCHES %d\n", bc);
	for(p = s->products; p != NULL; p = p->next){
		for (b = p->head; b != NULL; b = b->next){
			fprintf(fp, "%s %d %d %d\n", p->id, b->id, b->qty, b->cost);
		}
	}
	fclose(fp);
	return 0;
}

static int read_line(FILE *fp, char *buf, int size){
	size_t len;
	if(fgets(buf, size, fp) == NULL){
		return 0;
	}
	len = strlen(buf);
	while(len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')){
		buf[--len] = '\0';
	}
	return 1;
}

int storage_load(Store *s, const char *path){
	FILE *fp = fopen(path, "r");
	Store t;
	char line[256];
	int i, n, c;
	if(fp == NULL){
		return -1;
	}
	store_init(&t);
	read_line(fp, line, sizeof line);
	sscanf(line, "NEXT_BATCH %d", &t.next_batch_id);
	read_line(fp, line, sizeof line);
	sscanf(line, "PRODUCTS %d", &n);
	for(i = 0; i < n; i++){
		char pid[16];
		int price = -1;
		Product *p;
		read_line(fp, line, sizeof line);
		sscanf(line, "%15s %d", pid, &price);
		read_line(fp, line, sizeof line);
		p = store_add_product(&t, pid, line);
		p->price = price;
	}
	read_line(fp, line, sizeof line);
	c = 0;
	sscanf(line, "PROMO %d", &c);
	if(c == 1){
		read_line(fp, line, sizeof line);
		sscanf(line, "%15s %d %15s %d", t.promo.a, &t.promo.n, t.promo.b, &t.promo.p);
		t.has_promo = 1;
	}
	read_line(fp, line, sizeof line);
	sscanf(line, "TOTALS %d %d %d", &t.revenue, &t.cogs, &t.gift_cost);
	read_line(fp, line, sizeof line);
	sscanf(line, "BATCHES %d", &n);
	for(i = 0; i < n; i++){
		char pid[16];
		int bid, qty, cost;
		Product *p;
		read_line(fp, line, sizeof line);
		sscanf(line, "%15s %d %d %d", pid, &bid, &qty, &cost);
		p = store_find(&t, pid);
		if(p != NULL){
			product_add_batch(p, bid, qty, cost);
		}
	}
	fclose(fp);
	store_free(s);
	*s = t;
	return 0;
}
