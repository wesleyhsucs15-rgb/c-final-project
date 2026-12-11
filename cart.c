#include<stdio.h>
#include<string.h>
#include"store.h"
#include<stdlib.h>
cart* find_cart(store*s,char cid[])
{
    cart *cur=s->head_cart;
    while(cur!=NULL)
    {
        if(strcmp(cur->id,cid)!=0)
        {
            cur=cur->next;
        }
        else
        {
            break;
        }
    }
    if(cur==NULL)
    {
        return NULL;
    }
    return cur;
}
void cmd_cart(store *s,char cid[])
{
    cart *new=malloc(sizeof(cart));
    strcpy(new->id,cid);
    new->head_item=NULL;
    new->next=s->head_cart;
    s->head_cart=new;
    printf("OK CART %s\n",cid);
}
void cmd_add(store *s,char cid[],char pid[],int qty)
{
    cart *c=find_cart(s,cid);
    if(c==NULL)
    {
        printf("ERR NO_CART\n");
        return;
    }
    if(find_product(s,pid)==NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    cart_item *pre=NULL;
    cart_item *cur=c->head_item;
    while(cur!=NULL&&strcmp(cur->id,pid)<0)
    {
        pre=cur;
        cur=cur->next;
    }
    if(cur!=NULL&&strcmp(cur->id,pid)==0)
    {
        cur->qty+=qty;
        printf("OK ADD %s %s %d\n",cid,pid,cur->qty);
    }
    else
    {
        cart_item *new=malloc(sizeof(cart_item));
        strcpy(new->id,pid);
        new->qty=qty;
        new->next=cur;
        if(pre==NULL)
        {
            c->head_item=new;
        }
        else
        {
            pre->next=new; 
        }
         printf("OK ADD %s %s %d\n",cid,pid,new->qty);
    }
   
    return;
}
void free_cart(store *s,char cid[])
{
    cart *pre=NULL;
    cart *cur=s->head_cart;
    while(cur!=NULL&&strcmp(cur->id,cid)!=0)
    {
        pre=cur;
        cur=cur->next;
    }
    if (cur == NULL) 
    {
        return;
    }
    if(pre==NULL)
    {
        s->head_cart=cur->next;
    }
    else
    {
        pre->next=cur->next;
    }
    while(cur->head_item!=NULL)
    {
        cart_item *t=cur->head_item->next;
        free(cur->head_item);
        cur->head_item=t;
    }
    free(cur);
    return;
}
void cmd_checkout(store *s,char cid[])
{
    cart *c=find_cart(s,cid);
    if(c==NULL)
    {
        printf("ERR NO_CART\n");
        return;
    }
    cart_item *item=c->head_item;
    int promo_ok=0;
    while(item!=NULL)
    {
        product *p=find_product(s,item->id);
        if(p->sell==NO_PRICE)
        {
            printf("ERR NO_PRICE\n");
            free_cart(s, cid);
            return;
        }
        if(product_stock(p)<item->qty)
        {
            printf("ERR INSUFFICIENT %s\n",item->id);
            free_cart(s, cid);
            return;
        }

        if(s->pro.isprom==1&&strcmp(item->id,s->pro.aid)==0&&item->qty>=s->pro.n)
        {
            promo_ok=1;
        }
        item=item->next;
    }
    printf("RECEIPT %s\n",cid);
    int total=0;
    int cost=0;
    item=c->head_item;
    while(item!=NULL)
    {
        product *p=find_product(s,item->id);
        int sub=item->qty*p->sell;
        if(promo_ok==1&&strcmp(item->id,s->pro.bid)==0)
        {
            sub=(item->qty*p->sell*s->pro.p+50)/100;
            printf("  %s x%d @%d *%d%% = %d\n",item->id,item->qty,p->sell,s->pro.p,sub);
        }
        else
        {
            printf("  %s x%d @%d = %d\n",item->id,item->qty,p->sell,sub);
        }
        total+=sub;
       
        int need=item->qty;
        while(need>0)
        {
            batch *b=p->oldbatch;
            int take;
            if(b->rest>need)
            {
                take=need;
            }
            else
            {
                take=b->rest;
            }
            cost+=take*b->unit_cost;
            b->rest-=take;
            need-=take;
            if(b->rest==0)
            {
                p->oldbatch=b->next;
                if(p->oldbatch==NULL)
                {
                    p->newbatch=NULL;
                }
                free(b);
            }
           
        }
        item=item->next;
    }
    printf("TOTAL %d\nCOST %d\n",total,cost);
    int gift_need=total/1000;
    int gift_given=0,i;
    int gift_cost=0;
    for(i=0;i<gift_need;i++)
    {
        product *best=NULL;
        product *p=s->head_product;
        int lowest_profile=0;
        while(p!=NULL)
        {
            if(p->sell!=NO_PRICE&&p->oldbatch!=NULL)
            {
                if(best==NULL||lowest_profile>p->sell-p->oldbatch->unit_cost)
                {
                    best=p;
                    lowest_profile=p->sell-p->oldbatch->unit_cost;
                }
            }
            p=p->next;
        }
        if(best==NULL)
        {
            break;
        }
        batch *b=best->oldbatch;
        b->rest-=1;
        printf("GIFT %s @%d\n",best->id,b->unit_cost);
        gift_cost+=b->unit_cost;
        gift_given+=1;
        if(b->rest==0)
        {
            best->oldbatch=best->oldbatch->next;
            if(best->oldbatch==NULL)
            {
                best->newbatch=NULL;
            }
            free(b);
        }
        
    }
    s->giftcost+=gift_cost;
    if(gift_given==0)
    {
        printf("GIFT none\n");
    }
    if(gift_given<gift_need)
    {
        printf("GIFT_SHORT %d\n",gift_need-gift_given);
    }
    
    printf("PROFIT %d\n",total-cost-gift_cost);
    s->inmoney+=total;
    s->cost+=cost;
    free_cart(s,cid);
    return;
}