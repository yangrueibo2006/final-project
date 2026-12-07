#ifndef STORE_H
#define STORE_H

typedef struct Batch{
	int id, qty, cost;
	struct Batch *next;
}Batch;

typedef struct Product{
	char id[16];
	char name[32];
	int price;
	Batch *head, *tail;
	struct Product *next;
}Product;

typedef struct{
	char a[16];
	int n;
	char b[16];
	int p;
}Promo;

typedef struct{
	Product *products;
	int next_batch_id;
	int has_promo;
	Promo promo;
	int revenue, cogs, gift_cost;
}Store;

Product *store_pick_gift(const Store *s);

void store_init(Store *s);
void store_free(Store *s);
Product *store_find(const Store *s, const char *pid);
Product *store_add_product(Store *s, const char *pid, const char *name);
void product_add_batch(Product *p, int id, int qty, int cost);
int product_stock(const Product *p);
int product_take(Product *p, int qty);
int store_import(Store *s, const char *path);
void store_print_query(const Product *p);
void store_print_report(const Store *s);

#endif
