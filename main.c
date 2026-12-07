#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"
#include "cart.h"
#include "storage.h"

int main(void){
	Store store;
	Carts carts;
	char line[256];
	store_init(&store);
	carts_init(&carts);
	while(fgets(line, sizeof line, stdin) != NULL){
		char cmd[32] = "", a1[130] = "", a2[130] = "", a3[130] = "", a4[130] = "";
		sscanf(line, "%31s %129s %129s %129s %129s", cmd, a1, a2, a3, a4);
		if(strcmp(cmd, "IMPORT") == 0){
			int n = store_import(&store, a1);
			if(n < 0){
				puts("ERR FILE_OPEN");
			}else{
				printf("OK IMPORT %d\n", n);
			}
		}
		else if(strcmp(cmd, "PRICE") == 0){
			Product *p = store_find(&store, a1);
			if(p == NULL){
				puts("ERR NO_PRODUCT");
			}else{
				p->price = atoi(a2);
				printf("OK PRICE %s %d\n", a1, p->price);
			}
		}
		else if(strcmp(cmd, "QUERY") == 0){
			Product *p = store_find(&store, a1);
			if(p == NULL){
				puts("ERR NO_PRODUCT");
			}else{
				store_print_query(p);
			}
		}
		else if(strcmp(cmd, "PROMO") == 0){
			strncpy(store.promo.a, a1, sizeof store.promo.a - 1);
			store.promo.n = atoi(a2);
			strncpy(store.promo.b, a3, sizeof store.promo.b - 1);
			store.promo.p = atoi(a4);
			store.has_promo = 1;
			puts("OK PROMO");
		}
		else if(strcmp(cmd, "CART") == 0){
			cart_create(&carts, a1);
			printf("OK CART %s\n", a1);
		}
		else if(strcmp(cmd, "ADD") == 0){
			Cart *c = cart_find(&carts, a1);
			if(c == NULL){
				puts("ERR NO_CART");
			}
			else if(store_find(&store, a2) == NULL){
				puts("ERR NO_PRODUCT");
			}else{
				printf("OK ADD %s %s %d\n", a1, a2, cart_add(c, a2, atoi(a3)));
			}
		}
		else if(strcmp(cmd, "CHECKOUT") == 0){
			cart_checkout(&carts, &store, a1);
		}
		else if(strcmp(cmd, "SAVE") == 0){
			if(storage_save(&store, a1) < 0){
				puts("ERR FILE_OPEN");
			}else{
				puts("OK SAVE");
			}
		}
		else if(strcmp(cmd, "LOAD") == 0){
			if(storage_load(&store, a1) < 0){
				puts("ERR FILE_OPEN");
			}else{
				carts_free(&carts);
				carts_init(&carts);
				puts("OK LOAD");
			}
		}
		else if(strcmp(cmd, "REPORT") == 0){
			store_print_report(&store);
		}
		else if(strcmp(cmd, "QUIT") == 0){
			store_free(&store);
			store_free(&store);
			puts("BYE");
			return 0;
		}
	}
	store_free(&store);
	carts_free(&carts);
	return 0;
}
