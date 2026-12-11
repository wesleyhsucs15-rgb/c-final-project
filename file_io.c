#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"
void cmd_import(store* s, char filename[])
{
    FILE* fr=fopen(filename,"r");
    if(fr==NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }
    char line[MAX_LINE_LEN];
    int count=0;

    while (fgets(line,sizeof(line),fr)!=NULL)
    {
        char *p1,*p2,*p3;
        p1=strstr(line,"###");
        p2=strstr(line,"@@@");
        p3=strstr(line,"&&&");
        if(p1==NULL||p2==NULL||p3==NULL)
        {
            continue;
        }
        *p1='\0';
        *p2='\0';
        *p3='\0';
        int qty=atoi(p2+3);
        int unit_cost=atoi(p3+3);
        product *p=get_or_create_product(s,line,(p1+3));
        add_batch(p,s->batch_id,qty,unit_cost);
        s->batch_id+=1;
        count+=1;
    }
    fclose(fr);
    printf("OK IMPORT %d\n",count);
}
void cmd_save(store *s,char filename[])
{
    FILE *fw=fopen(filename,"w");
    if(fw==NULL)
    {   
        printf("ERR FILE_OPEN\n");
        return;
    }

    fprintf(fw,"NEXT_BATCH %d\n",s->batch_id);
    
    int count=0;
    product *c=s->head_product;
    while(c!=NULL)
    {
        count++;
        c=c->next;
    }
    fprintf(fw,"PRODUCTS %d\n",count);

    c=s->head_product;
    while(c!=NULL)
    {
       fprintf(fw,"%s %d\n%s\n",c->id,c->sell,c->name);
        c=c->next;
    }

    fprintf(fw,"PROMO %d\n",s->pro.isprom);
    if(s->pro.isprom)
    {
        fprintf(fw,"%s %d %s %d\n",s->pro.aid,s->pro.n,s->pro.bid,s->pro.p);
    }

    fprintf(fw,"TOTALS %d %d %d\n",s->inmoney,s->cost,s->giftcost);

    c=s->head_product;
    count=0;
    while(c!=NULL)
    {
        batch *b=c->oldbatch;
        while(b!=NULL)
        {
            count++;
            b=b->next;
        }
        c=c->next;
    }
    fprintf(fw,"BATCHES %d\n",count);
    c=s->head_product;
    while(c!=NULL)
    {
        batch *b=c->oldbatch;
        while(b!=NULL)
        {
            fprintf(fw,"%s %d %d %d\n",c->id,b->id,b->rest,b->unit_cost);
            b=b->next;
        }
        c=c->next;
    }
    fclose(fw);
    printf("OK SAVE\n");
}

void cmd_load(store *s,char filename[])
{
    FILE *fr=fopen(filename,"r");
    if(fr==NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }
    store_free_all(s);
    store_init(s);

    char line[MAX_LINE_LEN];
    fgets(line, sizeof(line), fr);
    sscanf(line,"NEXT_BATCH %d",&s->batch_id);
    //product
    int count=0,i;
    fgets(line,sizeof(line),fr);
    sscanf(line,"PRODUCTS %d",&count);
    for ( i = 0; i < count; i++)
    {
        char pid[MAX_ID_LEN];
        int sell;
        fgets(line,sizeof(line),fr);
        sscanf(line,"%s %d",pid,&sell);
        fgets(line,sizeof(line),fr);
        line[strcspn(line,"\r\n")]='\0';
        product *p=get_or_create_product(s,pid,line);
        p->sell=sell;
    }
    //promo
    fgets(line,sizeof(line),fr);
    sscanf(line,"PROMO %d",&s->pro.isprom);
    if (s->pro.isprom == 1)
    {
        fgets(line,sizeof(line),fr);
        sscanf(line,"%s %d %s %d",s->pro.aid,&s->pro.n,s->pro.bid,&s->pro.p);
    }
    //total
    fgets(line,sizeof(line),fr);
    sscanf(line,"TOTALS %d %d %d",&s->inmoney,&s->cost,&s->giftcost);
    //batch
    fgets(line,sizeof(line),fr);
    count=0;
    sscanf(line,"BATCHES %d",&count);
    for ( i = 0; i < count; i++)
    {
        char pid[MAX_ID_LEN];
        int bid,qty,unit_cost;
        fgets(line,sizeof(line),fr);
        sscanf(line,"%s %d %d %d",pid,&bid,&qty,&unit_cost);
        product *p =find_product(s,pid);
        add_batch(p,bid,qty,unit_cost);
    }
    fclose(fr);
    printf("OK LOAD\n");
} 