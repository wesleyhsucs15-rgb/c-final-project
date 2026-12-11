#include<stdio.h>
#include<string.h>
#include"store.h"
#include<stdlib.h>
void store_init(store* s)
{
    s->head_product=NULL;
    s->head_cart=NULL;
    s->pro.aid[0]='\0';
    s->pro.bid[0]='\0';
    s->pro.isprom=0;
    s->pro.n=0;
    s->pro.p=100;
    s->inmoney=0;
    s->cost=0;
    s->batch_id=1;
    s->giftcost=0;
}
void store_free_all(store* s)
{
    product *p=s->head_product;
    while (p!=NULL)
    {
        product *next_p=p->next;
        batch *b=p->oldbatch;
        while (b!=NULL)
        {
            batch *next_b=b->next;
            free(b);
            b=next_b;
        }
        free(p);
        p=next_p;
    }
    s->head_product=NULL;
    cart *c=s->head_cart;
    while (c!=NULL)
    {
        cart *next_c=c->next;
        cart_item *item=c->head_item;
        while (item != NULL)
        {
            cart_item *next_item=item->next;
            free(item);
            item=next_item;
        }
        free(c);
        c=next_c;
    }
    s->head_cart = NULL;
}

product* find_product(store* s,char pid[])
{
    product* c=s->head_product;
    while(c!=NULL&&strcmp(pid,c->id)!=0)
    {
       c=c->next;
       if(c==NULL)
       {
        return NULL;
       }
    }
    return c;
}
product* get_or_create_product(store *s,char pid[],char name[])
{
    product* pre=NULL;
    product* cur=s->head_product;
    while(cur!=NULL&&strcmp(cur->id,pid)<0)
    {
        pre=cur;
        cur=cur->next;
    }
    if(cur!=NULL&&strcmp(cur->id,pid)==0)
    {
        return cur;
    }
    product* new=malloc(sizeof(product));
    strcpy(new->name,name);
    strcpy(new->id,pid);
    new->sell=NO_PRICE;
    new->newbatch=NULL;
    new->oldbatch=NULL;
    if(pre==NULL)
    {
        s->head_product=new;
        new->next=cur;
    }
    else
    {
        pre->next=new;
        new->next=cur;
    }
    return new;
}
void add_batch(product* p,int bid,int qty,int unit_cost)
{
    batch* new=malloc(sizeof(batch));
    new->id=bid;
    new->rest=qty;
    new->unit_cost=unit_cost;
    new->next=NULL;
    if(p->oldbatch==NULL)
    {
        p->newbatch=new;
        p->oldbatch=new;
    }
    else
    {
       p->newbatch->next=new;
       p->newbatch=new;
    }
    return;
}
int product_stock(product* p)
{
    int t=0;
    batch* b=p->oldbatch;
    while(b!=NULL)
    {
       t=t+b->rest;
       b=b->next;
    }
    return t;
    
}
void cmd_price(store* s,char pid[],int price)
{
    if(find_product(s,pid)==NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    else
    {
       find_product(s,pid)->sell=price;
       printf("OK PRICE %s %d\n",pid,price);
    }
    return;
}
void cmd_query(store* s,char pid[])
{
    product* t=find_product(s,pid);
    if(t==NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    else
    {
        int n=product_stock(t);
        if(t->sell==NO_PRICE)
        {
            printf("QUERY %s %s price=none stock=%d\n",t->id,t->name,n);
        }
        else
        {
            printf("QUERY %s %s price=%d stock=%d\n",t->id,t->name,t->sell,n);
        }
    }
    batch* cur=t->oldbatch;
    while(cur!=NULL)
    {
        printf("  #%d qty=%d cost=%d\n",cur->id,cur->rest,cur->unit_cost);
        cur=cur->next;
    }
    
    return;
}
void cmd_report(store* s)
{
    printf("REPORT\n");
    product* pcur=s->head_product;
    
    while(pcur!=NULL)
    {
        batch* bcur=pcur->oldbatch;
        int stock=0,value=0;
        while(bcur!=NULL)
        {
            stock=stock+bcur->rest;
            value=value+bcur->unit_cost*bcur->rest;
            bcur=bcur->next;
        }
        if(stock!=0)
        {
          printf("  %s stock=%d value=%d\n",pcur->id,stock,value);  
        }
        pcur=pcur->next;
    }
    printf("REVENUE %d\nCOGS %d\nGIFTCOST %d\nPROFIT %d\n",s->inmoney,s->cost,s->giftcost,s->inmoney-s->cost-s->giftcost);
    return;
}
void cmd_promo(store *s,char aid[],char bid[],int n, int p)
{
    s->pro.isprom=1;
    strcpy(s->pro.aid,aid);
    strcpy(s->pro.bid,bid);
    s->pro.n=n;
    s->pro.p=p;
    printf("OK PROMO\n");
}