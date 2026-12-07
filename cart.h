#ifndef CART_H
#define CART_H
#include "store.h"

typedef struct CartItem{
	char pid[16];
	int qty;
	struct CartItem *next;
}CartItem;

typedef struct Cart{
	char id[16];
	CartItem *items;
	struct Cart *next;
}Cart;

typedef struct{
	Cart *head;
}Carts;

void carts_init(Carts *cs);
void carts_free(Carts *cs);
Cart *cart_find(const Carts *cs, const char *cid);
void cart_create(Carts *cs, const char *cid);
int cart_add(Cart *c, const char *pid, int qty);
int cart_qty(const Cart *c, const char *pid);
void cart_checkout(Carts *cs, Store *st, const char *cid);

#endif
