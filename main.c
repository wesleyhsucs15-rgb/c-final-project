#include<stdio.h>
#include<string.h>
#include"store.h"
int main()
{
    store s;
    store_init(&s);
    char line[MAX_LINE_LEN];
    while(fgets(line,sizeof(line),stdin)!=NULL)
    {
        char cmd[MAX_NAME_LEN];
        if(sscanf(line,"%s",cmd)!=1)
        {
            continue;
        }
        if(strcmp(cmd,"QUIT")==0)
        {
            store_free_all(&s);
            printf("BYE\n");
            return 0;
        }
        else if(strcmp(cmd,"IMPORT")==0)
        {
            char filename[MAX_LINE_LEN];
            sscanf(line,"%*s %s",filename);
            cmd_import(&s,filename);
        }
        else if(strcmp(cmd,"PRICE")==0)
        {
            char pid[MAX_ID_LEN];
            int price;
            sscanf(line,"%*s %s %d",pid,&price);
            cmd_price(&s,pid,price);
        }
        else if(strcmp(cmd,"QUERY")==0)
        {
            char pid[MAX_ID_LEN];
            sscanf(line,"%*s %s",pid);
            cmd_query(&s,pid);
        }
        else if(strcmp(cmd,"REPORT")==0)
        {
            cmd_report(&s);
        }
        else if(strcmp(cmd,"CART") == 0)
        {
            char cid[MAX_ID_LEN];
            sscanf(line,"%*s %s", cid);
            cmd_cart(&s,cid);
        }
        else if(strcmp(cmd,"ADD") == 0)
        {
            char cid[MAX_ID_LEN];
            char pid[MAX_ID_LEN];
            int qty;
            sscanf(line,"%*s %s %s %d",cid,pid,&qty);
            cmd_add(&s,cid,pid,qty);
        }
        else if(strcmp(cmd,"CHECKOUT") == 0)
        {
            char cid[MAX_ID_LEN];
            sscanf(line,"%*s %s",cid);
            cmd_checkout(&s,cid);
        }
        else if (strcmp(cmd, "PROMO") == 0)
        {
            char aid[MAX_ID_LEN];
            char bid[MAX_ID_LEN];
            int n,p;
            sscanf(line, "%*s %s %d %s %d",aid,&n,bid,&p);
            cmd_promo(&s,aid,bid,n,p);
        }
        else if (strcmp(cmd, "SAVE") == 0)
        {
            char fname[MAX_LINE_LEN];
            sscanf(line,"%*s %s",fname);
            cmd_save(&s,fname);
        }
        else if (strcmp(cmd,"LOAD")==0)
        {
            char fname[MAX_LINE_LEN];
            sscanf(line,"%*s %s",fname);
            cmd_load(&s,fname);
        }
            
    }
    store_free_all(&s);
    return 0;
}