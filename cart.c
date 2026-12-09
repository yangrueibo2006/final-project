#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cart.h"

void carts_init(Carts *cs){
	cs->head = NULL;
}

static void cart_free(Cart *c){
	while(c->items != NULL){
		CartItem *it = c->items;
		c->items = it->next;
		free(it);
	}
	free(c);
}

void carts_free(Carts *cs){
	while(cs->head != NULL){
		Cart *c = cs->head;
		cs->head = c->next;
		cart_free(c);
	}
}

Cart *cart_find(const Carts *cs, const char *cid){
	Cart *c;
	for(c = cs->head; c != NULL; c = c->next){
		if(strcmp(c->id, cid) == 0){
			return c;
		}
	}
	return NULL;
}

void cart_create(Carts *cs, const char *cid){
	Cart *c = calloc(1, sizeof *c);
	if(c == NULL){
		exit(1);
	}
	strncpy(c->id, cid, sizeof c->id - 1);
	c->next = cs->head;
	cs->head = c;
}

int cart_add(Cart *c, const char *pid, int qty){
	CartItem **pp = &c->items;
	CartItem *it;
	while(*pp != NULL && strcmp((*pp)->pid, pid) < 0){
		pp = &(*pp)->next;
	}
	if(*pp != NULL && strcmp((*pp)->pid, pid) == 0){
		(*pp)->qty += qty;
		return (*pp)->qty;
	}
	it = calloc(1, sizeof *it);
	if(it == NULL){
		exit(1);
	}
	strncpy(it->pid, pid, sizeof it->pid - 1);
	it->qty = qty;
	it->next = *pp;
	*pp = it;
	return qty;
}

int cart_qty(const Cart *c, const char *pid){
	const CartItem *it;
	for(it = c->items; it != NULL; it = it->next){
		if(strcmp(it->pid, pid) == 0){
			return it->qty;
		}
	}
	return 0;
}

static int check_items(const Cart *c, const Store *st){
	const CartItem *it;
	for(it = c->items; it != NULL; it = it->next){
		const Product *p = store_find(st, it->pid);
		if(p->price < 0){
			puts("ERR NO_PRICE");
			return 0;
		}
		if(product_stock(p) < it->qty){
			printf("ERR INSUFFICIENT %s\n", it->pid);
			return 0;
		}
	}
	return 1;
}

void cart_checkout(Carts *cs, Store *st, const char *cid){
	Cart **pp = &cs->head;
	Cart *c;
	CartItem *it;
	int total = 0, cost = 0, gift_cost = 0;
	while(*pp != NULL && strcmp((*pp)->id, cid) != 0){
		pp = &(*pp)->next;
	}
	if(*pp == NULL){
		puts("ERR NO_CART");
		return;
	}
	c = *pp;
	*pp = c->next;
	if(!check_items(c, st)){
		cart_free(c);
		return;
	}
	printf("RECEIPT %s\n", c->id);
	for(it = c->items; it != NULL; it = it->next){
		Product *p = store_find(st, it->pid);
		int pct = 100, sub;
		if (st->has_promo && strcmp(p->id, st->promo.b) == 0 && cart_qty(c, st->promo.a) >= st->promo.n){
			pct = st->promo.p;
		}
		sub = (p->price * it->qty * pct + 50) / 100;
		if (pct == 100){
			printf("  %s x%d @%d = %d\n", p->id, it->qty, p->price, sub);
		}else{
			printf("  %s x%d @%d *%d%% = %d\n", p->id, it->qty, p->price, pct, sub);
		}
		total += sub;
		cost += product_take(p, it->qty);
	}
	printf("TOTAL %d\nCOST %d\n", total, cost);
	int gifts = total / 1000, given = 0;
	while(given < gifts){
		Product *g = store_pick_gift(st);
		int gc;
		if(g == NULL){
			break;
		}
		gc = product_take(g, 1);
		printf("GIFT %s @%d\n", g->id, gc);
		gift_cost += gc;
		given++;
	}
	if(given == 0){
		puts("GIFT none");
	}
	if (given < gifts){
		printf("GIFT_SHORT %d\n", gifts - given);
	}
	printf("PROFIT %d\n", total - cost - gift_cost);
	st->revenue += total;
	st->cogs += cost;
	st->gift_cost += gift_cost;
	cart_free(c);
}
