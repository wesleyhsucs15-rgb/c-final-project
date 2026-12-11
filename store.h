#ifndef STORE_H
#define STORE_H
#define MAX_ID_LEN 16
#define MAX_NAME_LEN 32
#define MAX_LINE_LEN 256
#define NO_PRICE -1
typedef struct batch
{
    int id;
    int rest;
    int unit_cost;
    struct batch* next;
    
}batch;

typedef struct product
{
    char id[16];
    char name[32];
    int sell;
    batch* newbatch;
    batch* oldbatch;
    struct product* next;
    
}product;

typedef struct prom
{
    int isprom;
    char aid[16];
    int n;
    char bid[16];
    int p;
}prom;

typedef struct cart_item
{
    char id[16];
    int qty;
    struct cart_item* next;
}cart_item;

typedef struct cart
{
    char id[16];
    cart_item* head_item;
    struct cart* next;

}cart;

typedef struct store
{
    product* head_product;
    cart* head_cart;
    int batch_id;
    prom pro;
    int inmoney;
    int cost;
    int giftcost;
}store;

void store_init(store *s);
void store_free_all(store *s);
product* find_product(store* s,char pid[]);
product* get_or_create_product(store *s,char pid[],char name[]);
void add_batch(product* p,int bid,int qty,int unit_cost);
int product_stock(product* p);
void cmd_query(store* s,char pid[]);
void cmd_price(store* s,char pid[],int price);
void cmd_report(store* s);
void cmd_import(store* s, char filename[]);
cart* find_cart(store*s,char cid[]);
void cmd_cart(store *s,char cid[]);
void free_cart(store *s,char cid[]);
void cmd_checkout(store *s,char cid[]);
void cmd_add(store *s,char cid[],char pid[],int qty);
void cmd_promo(store *s,char aid[],char bid[],int n, int p);
void cmd_load(store *s,char filename[]);
void cmd_save(store *s,char filename[]);
#endif