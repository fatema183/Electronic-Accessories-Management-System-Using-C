#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define ACTUAL_FILE "elctronics_data.txt"
#define TEMP_FILE "temp.txt"

typedef struct elect
{
    int product_id;
    char product_name[50];
    char company_name[50];
    char model_name[50];
    int manufacture_year;
    int price;
}elect;

int file_open_one(FILE **fp, char *file, const char *mode);
int file_open_two(
    FILE **fp1 ,char *file1, const char *mode1, 
    FILE **fp2, char *file2, const char *mode2
);

void menu ();
void printline();
void printheader();
void insert();
void display();

void search();
void search_by_product_id();
void search_by_product_name();
void search_by_company_name();
void search_by_model_name();
void search_by_manufacturer_year();
void search_by_price();

void update();

int count_records();

void sort();
void sort_by_id();
void sort_by_product_name();
void sort_by_company_name();
void sort_by_model_name();
void sort_by_manufact_year();
void sort_by_price();

void delete();
void delete_by_id();
void delete_by_p_name();
void delete_by_c_name();
void delete_by_m_name();
void delete_by_manufact_year();
void delete_by_price();

int  main()
{
    menu();
    return 0;
}

void printline()
{
    for(int i=0;i<170;i++)
        printf("-");
    printf("\n");
}
void printheader()
{
    printline();
    printf("product_id\t\tproduct_name\t\t\t\tcompany_name\t\t\tmodel_name\t\t\tmanufact_year\t\t\tprice\n");
    printline();
}

int file_open_one(FILE **fp , char *file, const char *mode){
    *fp = fopen(file, mode);
    if(*fp == NULL){
        printf("Error in opening file \n");
        return 1;
        exit(-1);
    }
    else return 0;
}

int file_open_two(FILE **fp1, char *file1, const char *mode1, FILE **fp2, char *file2, const char *mode2)
{
    *fp1 = fopen(file1, mode1);
    *fp2 = fopen(file2, mode2);

    if(fp1 == NULL || fp2 == NULL){
        printf("Error in opening file \n");
        if (*fp1 != NULL)
            fclose(*fp1);

        if (*fp2 != NULL)
            fclose(*fp2);

        return 1;
        exit(-1);
    }
    else return 0;
}

int  count_records()
{
    elect p;
    FILE *fp;
    int count=0;
    
    if(file_open_one(&fp, ACTUAL_FILE, "r")==0){
        while (fread(&p, sizeof(p), 1, fp)){
            count++;
        }
        fclose(fp);
    }
    return count;
}

void menu()
{
    int choice,n;
    printf("\n");
    printline();
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>    WELCOME TO OUR SHOP    <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
    do{
        enter1:
        printline();
        printf("\t\t\t\t\t\t\t1.Add(insert) the details of the product.\n");
        printf("\t\t\t\t\t\t\t2.Display the detalis you have entered.\n");
        printf("\t\t\t\t\t\t\t3.Search the product.\n");
        printf("\t\t\t\t\t\t\t4.Update the detail of the product.\n");
        printf("\t\t\t\t\t\t\t5.Sort the product.\n");
        printf("\t\t\t\t\t\t\t6.delete the product.\n");
        printf("\t\t\t\t\t\t\t7.Exit.\n");
        printline();
        printf("Enter your choice\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                insert();
                break;
            case 2:
                display();
                break;
            
            case 3:
                search();
                break;
            
            case 4:
                update();
                break;
            
            case 5:
                sort();
                break;   
            
            case 6:
                delete();
                break;
            
            case 7:
                printline();
                printf("\nyou are exiting from the shop......\n\n");
                printline();
                goto exit1;
            
            default:
                printf("\nWrong choice!!\n");
                break;
        }
        printf("\nDo you want to continue for main task(insert,display,search,update,sort,delete)?\n\tYes=1\n\tNo=0\n");
        scanf("%d",&n);

        switch(n){
            case 1:
                goto enter1;
            case 0:
                goto exit1;
            default:
                printf("Wrong choice.\nChoose either 0 for Exit or 1 for Enter.\n\n");
        }
    }
    while(n==1);
    exit1:
    return;
}

void insert()
{
    FILE *fp;
    elect p;
    int i,choice;

    if(file_open_one(&fp, ACTUAL_FILE, "a") == 0){
        printf("\nHow many records you want to insert?\n");
        scanf("%d", &choice);

        printline();
        if (choice == 0){
            printf("\nYou are not going to insert any records..\n\n");
        }
        else{
            for (i = 0; i < choice; i++){
                printf("\n\nEnter the product ID");
                scanf("%d", &p.product_id);
                printf("Enter the product name");
                scanf("%s", p.product_name);
                printf("enter the company name");
                scanf("%s", p.company_name);
                printf("enter the model name");
                scanf("%s", p.model_name);
                printf("manufacturer year");
                scanf("%d", &p.manufacture_year);
                printf("enter the price of the product");
                scanf("%d", &p.price);
                fwrite(&p, sizeof(p), 1, fp);
            }
            printline();
            printf("%d records are inserted..\n\n", i);
        }
    }
    fclose(fp);
    return;
}

void display()
{
    elect p;
    FILE *fp;
    int count =0;

    count = count_records();

    if (file_open_one(&fp, ACTUAL_FILE, "r") == 0){
        if (count != 0){
            printf("\n\t\t\t<--------------------This are the details of the products--------------------->\n\n");
            printheader();
            while (fread(&p, sizeof(p), 1, fp))
            {
                printf("%d\t\t\t%s\t\t\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p.product_id, p.product_name, p.company_name, p.model_name, p.manufacture_year, p.price);
            }
            printline();
            printf("%d records are displayed..\n\n", count);
        }
        else{
            printf("\n");
            printline();
            printf("You have not inserted any record.\n");
            printline();
        }
    }
    fclose(fp);
    return;
}

void search()
{
    int choice,n;
    do{
        enter:
        printf("\n");
        printline();
        printf("1.search by product ID.\n");
        printf("2.search by product name.\n");
        printf("3.search by company name.\n");
        printf("4.search by model name.\n");
        printf("5.search by manufacturer year.\n");
        printf("6.search by price.\n");
        printline();
        printf("\n\nEnter the choice for search  :  ");
        scanf("%d",&choice);

        switch(choice){
            case 1:{
                search_by_product_id();
                break;
            }
            case 2:{
                search_by_product_name();
                break;
            }
            case 3:{
                search_by_company_name();
                break;
            }
            case 4:{
                search_by_model_name();
                break;
            }
            case 5:{
                search_by_manufacturer_year();
                break;
            }
            case 6:{
                search_by_price();
                break;
            }
            default:
                printf("\nOut of choice\n");
        }   
        printf("\n\t\tDo you want to continue to search further.\n\t\t1 for Yes\n\t\t0 for No.");
        scanf("%d",&n);

        switch(n){
            case 1:
                goto enter;
            case 0:
                printf("\n\t\tYou are out of the search department.\n");
                break;
            default:
                printf("\n\t\tOut of choice.\n");
                break;
        }    
    }
    while(n==1);
    
}
void search_by_product_id()
{
    FILE *fp1,*fp2;
    elect p;
    int id,i,count=0;
    
    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\n\nEnter the product ID  to be searched : \n");
        scanf("%d", &id);

        while (fread(&p, sizeof(p), 1, fp1)){
            if (p.product_id == id){
                fwrite(&p, sizeof(p), 1, fp2);
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);

    if(file_open_one(&fp2, TEMP_FILE,"r") == 0){
        if (count != 0){
            printheader();
            while (fread(&p, sizeof(p), 1, fp2)){
                if (p.product_id == id){
                    printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p.product_id, p.product_name, p.company_name, p.model_name, p.manufacture_year, p.price);
                }
            }
            printline();
            printf("%d record is matching with ID %d.\n\n", count, id);
        }
        else{
            printline();
            printf("No record is matching with product ID %d\n", id);
            printline();
        }
    }    
    fclose(fp2);
    return;
}
void search_by_product_name()
{
    FILE *fp1,*fp2;
    elect p;
    char product_name[20];
    int count=0;

    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\n\nEnter the product name  to be searched : ");
        scanf("%s", product_name);
        while (fread(&p, sizeof(p), 1, fp1)){
            if (strcmp(product_name, p.product_name) == 0){
                fwrite(&p, sizeof(p), 1, fp2);
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);

    if(file_open_one(&fp2, TEMP_FILE,"r") == 0 ){
        if (count != 0){
            printheader();
            while (fread(&p, sizeof(p), 1, fp2)){
                if (strcmp(product_name, p.product_name) == 0){
                    printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p.product_id, p.product_name, p.company_name, p.model_name, p.manufacture_year, p.price);
                }
            }
            printline();
            printf("%d records are matching with PRODUCT NAME %s.\n\n", count, product_name);
        }
        else{
            printline();
            printf("No record is matching with PRODUCT NAME %s\n", product_name);
            printline();
        }
    }    
    fclose(fp2);
}
void search_by_company_name()
{
    FILE *fp1,*fp2;
    elect p;
    char company_name[20];
    int count=0;

    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\n\nEnter the company name to be searched : \n");
        scanf("%s", company_name);
        while (fread(&p, sizeof(p), 1, fp1)){
            if (strcmp(company_name, p.company_name) == 0){
                fwrite(&p, sizeof(p), 1, fp2);
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);

    if(file_open_one(&fp2, TEMP_FILE, "r") == 0){
        if (count != 0){
            printheader();
            while (fread(&p, sizeof(p), 1, fp2)){
                if (strcmp(company_name, p.company_name) == 0){
                    printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p.product_id, p.product_name, p.company_name, p.model_name, p.manufacture_year, p.price);
                }
            }
            printline();
            printf("%d record is matching with COMPANY NAME %s.\n\n", count, company_name);
        }
        else{
            printline();
            printf("No record is matching with COMPANY NAME %s\n", company_name);
            printline();
        }
    }
    fclose(fp2);
}
void search_by_model_name()
{
    FILE *fp1,*fp2;
    elect p;
    char model_name[30];
    int count=0;

    if (file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\n\nEnter the model name to be searched");
        scanf("%s", model_name);
        while (fread(&p, sizeof(p), 1, fp1)){
            if (strcmp(model_name, p.model_name) == 0){
                fwrite(&p, sizeof(p), 1, fp2);
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);

    if(file_open_one(&fp2, TEMP_FILE, "r") == 0){
        if (count != 0){
            printheader();
            while (fread(&p, sizeof(p), 1, fp2)){
                if (strcmp(model_name, p.model_name) == 0){
                    printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p.product_id, p.product_name, p.company_name, p.model_name, p.manufacture_year, p.price);
                }
            }
            printline();
            printf("%d record is matching with MODEL NAME %s.\n\n", count, model_name);
        }
        else{
            printline();
            printf("No record is matching with MODEL NAME %s\n", model_name);
            printline();
        }
    }    
    fclose(fp2);
}
void search_by_manufacturer_year()
{
    FILE *fp1,*fp2;
    elect p;
    int manufacturer_year,count=0;

    if (file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\n\nEnter the manufacturer year");
        scanf("%d", &manufacturer_year);
        while (fread(&p, sizeof(p), 1, fp1)){
            if (p.manufacture_year == manufacturer_year){
                fwrite(&p, sizeof(p), 1, fp2);
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);
    
    if(file_open_one(&fp2, TEMP_FILE, "r") == 0){
        if (count != 0){
            printheader();
            while (fread(&p, sizeof(p), 1, fp2)){
                if (p.manufacture_year == manufacturer_year){
                    printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p.product_id, p.product_name, p.company_name, p.model_name, p.manufacture_year, p.price);
                }
            }
            printline();
            printf("%d record is matching with MUNUFACTURE YEAR %d.\n\n", count, manufacturer_year);
        }
        else{
            printline();
            printf("No record is matching with MANUFACTURE YEAR %d\n", manufacturer_year);
            printline();
        }
    }
    fclose(fp2);
}
void search_by_price()  
{
    FILE *fp1, *fp2;
    elect p;
    int price, count = 0;

    if (file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\n\nEnter the price to be searched");
        scanf("%d", &price);
        while (fread(&p, sizeof(p), 1, fp1)){
            if (p.price == price){
                fwrite(&p, sizeof(p), 1, fp2);
                count++;
            }
        }
    }
    fclose(fp2);

    if (file_open_one(&fp2, TEMP_FILE, "r") == 0){
        if (count != 0){
            printheader();
            while (fread(&p, sizeof(p), 1, fp2)){
                if (p.price == price){
                    printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p.product_id, p.product_name, p.company_name, p.model_name, p.manufacture_year, p.price);
                }
            }
            printline();
            printf("%d record is matching with PRODUCT PRICE %d.\n\n", count, price);
        }
        else{
            printline();
            printf("No record is matching with PRODUCT PRICE %d\n", price);
            printline();
        }
    }
    fclose(fp2);
}

void update()
{
    FILE *fp1,*fp2;
    elect p;
    int id,n,choice,ncount=0;

    if (file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        do{
            printf("\nEnter the product ID you want to update.");
            scanf("%d", &id);

            while (fread(&p, sizeof(p), 1, fp1)){
                if (id == p.product_id){
                    printf("\nId is matching.\n");

                    enter3:
                    printline();
                    printf("\n1. Update product Name");
                    printf("\n2. Update company name");
                    printf("\n3. Update model name");
                    printf("\n4. Update manufacturer year");
                    printf("\n5. Update price");
                    printf("\n6. Update whole record\n");
                    printline();

                    printf("\n\nEnter your choice = ");
                    scanf("%d", &choice);

                    switch (choice){
                        case 1:
                            printf("Enter the new product name.");
                            scanf("%s", p.product_name);
                            ncount++;
                            break;
                        case 2:
                            printf("Enter the new company name.");
                            scanf("%s", p.company_name);
                            ncount++;
                            break;
                        case 3:
                            printf("Enter the new model name.");
                            scanf("%s", p.model_name);
                            ncount++;
                            break;
                        case 4:
                            printf("Enter new manufacturer year.");
                            scanf("%d", &p.manufacture_year);
                            ncount++;
                            break;
                        case 5:
                            printf("Enter the new price");
                            scanf("%d", &p.price);
                            ncount++;
                            break;
                        case 6:
                            printf("enter the new product name");
                            scanf("%s", p.product_name);
                            printf("Enter the new company name");
                            scanf("%s", p.company_name);
                            printf("Enter the new model name");
                            scanf("%s", p.model_name);
                            printf("Enter the new manufacture year");
                            scanf("%d", &p.manufacture_year);
                            printf("Enter the new price");
                            scanf("%d", &p.price);
                            ncount++;
                            break;
                        default:
                            printf("\nout of the choice.\n");
                            break;
                    }
                    if (ncount == 0){
                        printline();
                        printf("\nNo records are updated..\n", ncount);
                        printline();
                    }
                    else{
                        printline();
                        printf("\n%d records are updated successfully..\n", ncount);
                        printline();
                    }
                    printf("\nDo you want to continue to update.?\nYes=1 and\nNo=0\n");
                    scanf("%d", &n);

                    switch (n){
                        case 1:
                            goto enter3;
                        case 0:
                            printf("\n\t\tYou are out of the search department.\n");
                            break;
                        default:
                            printf("\n\t\tOut of choice.\n");
                            break;
                    }
                }
                fwrite(&p, sizeof(p), 1, fp2);
            }
        } while (n == 1);
    }

    fclose(fp1);
    fclose(fp2);
    
    if(file_open_two(&fp1, ACTUAL_FILE, "w", &fp2, TEMP_FILE, "r") == 0){
        while (fread(&p, sizeof(p), 1, fp2)){
            fwrite(&p, sizeof(p), 1, fp1);
        }
        fclose(fp1);
        fclose(fp2);
    }        
    return;
}

void sort()
{
    int choice,n;
    do{
        enter4:
        printline();
        printf("\n1.Sort by PRODUCT ID\n2.Sort by PRODUCT NAME.\n3.Sort by COMPANY NAME.");
        printf("\n4.Sort by MODEL NAME.\n5.Sort by manufacture year\n6.Sort by PRODUCT PRICE.\n");
        printline();
        printf("\nEnter your choice for sort  :  ");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                sort_by_id();
                break;
            
            case 2:
                sort_by_product_name();
                break;

            case 3:
                sort_by_company_name();
                break;
            
            case 4:
                sort_by_model_name();
                break;
            
            case 5:
                sort_by_manufact_year();
                break;

            case 6:
                sort_by_price();
                break;

            default:
                printf("\nOut of the choice");
                break;
        }
        printf("Do you want to continue to sort?\n\t1 for yes and\n\t0 for no.\n");
        scanf("%d",&n);
        switch(n)
        {
            case 1:
                goto enter4;
            case 0:
                printf("\n\t\tYou are out of the search department.\n");
                break;
            default:
                printf("\n\t\tOut of choice.\n");
                break;
        }    
    }
    while(n==1); 
}
void sort_by_id()
{
    FILE *fp;
    int records=count_records();

    if (records == 0){
        printf("\nNo records available for sorting.\n");
        return;
    }

    elect p[records],temp;
    int i=0;

    if(file_open_one(&fp , ACTUAL_FILE, "r") == 0){
        while (fread(&p[i], sizeof(p[i]), 1, fp)){
            i++;
        }

        printf("\n\n\t\t\t\t-----Unsorted data by PRODUCT ID<-----\n\n");
        printheader();

        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }
        printline();
        for (i = 0; i < records; i++){
            for (int j = i + 1; j < records; j++)
            {
                if (p[i].product_id > p[j].product_id)
                {
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }
        printf("\n\n\t\t\t\t----->Sorted data by PRODUCT ID<-----\n\n");
        printheader();

        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }
        printf("\n");
        printline();
        fclose(fp);
    }
    return;
}
void sort_by_product_name()
{
    int i=0,records=count_records();
    elect p[records],temp;
    FILE *fp;
    
    if(file_open_one(&fp, ACTUAL_FILE, "r") == 0){
        while (fread(&p[i], sizeof(p[i]), 1, fp)){
            i++;
        }

        printf("\n\n\t\t\t\t-----Unsorted data by PRODUCT NAME<-----\n\n");
        printheader();

        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
            // fwrite(&p,sizeof(p),1,fp);
        }

        for (i = 0; i < records; i++){
            for (int j = i + 1; j < records; j++){
                if (strcmp(p[i].product_name, p[j].product_name) > 0){
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }
        printf("\n\n\t\t\t\t-----Sorted data by PRODUCT NAME<-----\n\n");
        printheader();
        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
            // fwrite(&p,sizeof(p),1,fp);
        }
        fclose(fp);
    }
}
void sort_by_company_name()
{
    int i=0,records=count_records();
    elect p[records],temp;
    FILE *fp;

    if (file_open_one(&fp, ACTUAL_FILE, "r") == 0){
        while (fread(&p[i], sizeof(p[i]), 1, fp)){
            i++;
        }

        printf("\n\n\t\t\t\t-----Unsorted data by COMPANY NAME<-----\n\n");
        printheader();

        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
            // fwrite(&p,sizeof(p),1,fp);
        }

        for (i = 0; i < records; i++){
            for (int j = i + 1; j < records; j++){
                if (strcmp(p[i].company_name, p[j].company_name) > 0){
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }
        printf("\n\n\t\t\t\t-----Sorted data by COMPANY NAME<-----\n\n");
        printheader();
        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
            // fwrite(&p,sizeof(p),1,fp);
        }
        fclose(fp);
    }
}
void sort_by_model_name()
{
    FILE *fp;
    int records=count_records();
    int i=0,j;
    elect p[records],temp;

    if(file_open_one(&fp, ACTUAL_FILE, "r") == 0){
        while (fread(&p[i], sizeof(p[i]), 1, fp)){
            i++;
        }

        printf("\n\n\t\t\t\t-----Unsorted data by MODEL NAME<-----\n\n");
        printheader();

        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }

        for (i = 0; i < records; i++){
            for (j = i + 1; j < records; j++){
                if (strcmp(p[i].model_name, p[j].model_name) > 0){
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }

        printf("\n\n\t\t\t\t-----Sorted data by MODEL NAME<-----\n\n");
        printheader();

        for (i = 0; i < records; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }
        fclose(fp);
    }
    return;
}
void sort_by_manufact_year()
{
    
    int nrecord=count_records();
    elect p[nrecord],temp;
    FILE *fp;
    int i=0;

    if(file_open_one(&fp, ACTUAL_FILE, "r") == 0){
        while (fread(&p[i], sizeof(p[i]), 1, fp)){
            i++;
        }
        printf("\n");

        printf("\n\n\t\t\t\t-----Unsorted data by MANUFACTURE YEAR<-----\n\n");
        printheader();

        for (int i = 0; i < nrecord; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }
        for (int i = 0; i < nrecord; i++){
            for (int j = i + 1; j < nrecord; j++){
                if (p[i].manufacture_year > p[j].manufacture_year)
                {
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }
        printf("\n\n\t\t\t\t-----Sorted data by MANUFACTURE YEAR-----\n\n");
        printheader();

        for (int i = 0; i < nrecord; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }
        fclose(fp);
    }
    return;
}
void sort_by_price()
{
    int nrecord=count_records();
    elect p[nrecord],temp;
    FILE *fp;
    int i=0;

    if(file_open_one(&fp, ACTUAL_FILE, "r") == 0){
        while (fread(&p[i], sizeof(p[i]), 1, fp)){
            i++;
        }
        printf("\n");

        printf("\n\n\t\t\t\t-----Unsorted data by PRICE<-----\n\n");
        printheader();

        for (int i = 0; i < nrecord; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }
        for (int i = 0; i < nrecord; i++){
            for (int j = i + 1; j < nrecord; j++){
                if (p[i].price > p[j].price){
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }
        printf("\n\n\t\t\t\t-----Sorted data by PRICE-----\n\n");
        printheader();

        for (int i = 0; i < nrecord; i++){
            printf("%d\t\t\t\t%s\t\t\t%s\t\t\t\t%s\t\t\t\t%d\t\t\t\t%d\n", p[i].product_id, p[i].product_name, p[i].company_name, p[i].model_name, p[i].manufacture_year, p[i].price);
        }
        fclose(fp);
    }
    return;
}

void delete()
{
    int choice,n;
    enter:
    do{
        printline();
        printf("\n1.Delete by product ID");
        printf("\n2.Delete by product name");
        printf("\n3.Delete by company name");
        printf("\n4.Delete by model name");
        printf("\n5.Delete by manufacture year");
        printf("\n6.Delete by price\n");
        printline();
        printf("\nEnter your choice");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                delete_by_id();
                break;
            case 2:
                delete_by_p_name();
                break;
            case 3:
                delete_by_c_name();
                break;
            case 4:
                delete_by_m_name();
                break;
            case 5:
                delete_by_manufact_year();
                break;
            case 6:
                delete_by_price();
                break;
            default:
                printf("\nOut of the choice.");
                break;
        }
        printf("\n\tDo you want to continue to delete?\n\t\t1 for yes\n\t\t0 for no.");
        scanf("%d",&n);
        switch(n){
            case 1:
                goto enter;
            case 0:
                printf("\n\t\tYou are out of the search department.\n");
                break;
            default:
                printf("\n\t\tOut of choice.\n");
                break;
        }    
    }
    while(n==1);
}
void delete_by_id()
{
    FILE *fp1,*fp2;
    int p_id,count=0;
    elect p;

    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\nEnter product ID  to delete");
        scanf("%d", &p_id);

        while (fread(&p, sizeof(p), 1, fp1)){
            if (p.product_id != p_id){
                fwrite(&p, sizeof(p), 1, fp2);
            }
            else{
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);
    
    if(file_open_two(&fp1, ACTUAL_FILE, "w", &fp2, TEMP_FILE, "r") == 0){
        while (fread(&p, sizeof(p), 1, fp2)){
            fwrite(&p, sizeof(p), 1, fp1);
        }
        if (count != 0){
            printline();
            printf("%d records deleted successfully.\n", count);
            printline();
        }
        else{
            printline();
            printf("No matching product ID found.\n");
            printline();
        }
    }
    fclose(fp1);
    fclose(fp2);
    return;
}
void delete_by_p_name()
{
    FILE *fp1,*fp2;
    int count=0;
    char p_name[30];
    elect p;

    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\nEnter the product name to be deleted");
        scanf("%s", p_name);

        while (fread(&p, sizeof(p), 1, fp1)){
            if (strcmp(p_name, p.product_name) != 0){
                fwrite(&p, sizeof(p), 1, fp2);
            }
            else{
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);
    
    if(file_open_two(&fp1, ACTUAL_FILE, "w", &fp2, TEMP_FILE, "r") == 0){
        while (fread(&p, sizeof(p), 1, fp2)){
            fwrite(&p, sizeof(p), 1, fp1);
        }
        if (count != 0){
            printline();
            printf("%d records deleted successfully.\n", count);
            printline();
        }
        else{
            printline();
            printf("No matching product ID found.\n");
            printline();
        }
    }
    fclose(fp1);
    fclose(fp2);
    return;
}
void delete_by_c_name()
{
    FILE *fp1,*fp2;
    int count=0;
    char c_name[30];
    elect p;

    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\nEnter the company name to be deleted");
        scanf("%s", c_name);

        while (fread(&p, sizeof(p), 1, fp1)){
            if (strcmp(c_name, p.company_name) != 0){
                fwrite(&p, sizeof(p), 1, fp2);
            }
            else{
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);

    if(file_open_two(&fp1, ACTUAL_FILE, "w", &fp2, TEMP_FILE, "r") == 0){
        while (fread(&p, sizeof(p), 1, fp2)){
            fwrite(&p, sizeof(p), 1, fp1);
        }
        if (count != 0){
            printline();
            printf("%d records deleted successfully.\n", count);
            printline();
        }
        else{
            printline();
            printf("No matching product ID found.\n");
            printline();
        }
    }
    fclose(fp1);
    fclose(fp2);
    return;
}
void delete_by_m_name()
{
    FILE *fp1,*fp2;
    int count=0;
    char m_name[30];
    elect p;
    
    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\nEnter the model name to be deleted");
        scanf("%s", m_name);

        while (fread(&p, sizeof(p), 1, fp1)){
            if (strcmp(m_name, p.model_name) != 0){
                fwrite(&p, sizeof(p), 1, fp2);
            }
            else{
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);
    
    if(file_open_two(&fp1, ACTUAL_FILE, "w", &fp2, TEMP_FILE, "r") == 0){
        while (fread(&p, sizeof(p), 1, fp2)){
            fwrite(&p, sizeof(p), 1, fp1);
        }
        if (count != 0){
            printline();
            printf("%d records deleted successfully.\n", count);
            printline();
        }
        else{
            printline();
            printf("No matching product ID found.\n");
            printline();
        }
    }
    fclose(fp1);
    fclose(fp2);
    return;
}
void delete_by_manufact_year()
{
    FILE *fp1,*fp2;
    elect p;
    int m_year,count = 0;

    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\nEnter the manufacture year to be deleted.");
        scanf("%d", &m_year);

        while (fread(&p, sizeof(p), 1, fp1)){
            if (m_year != p.manufacture_year){
                fwrite(&p, sizeof(p), 1, fp2);
            }
            else{
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);

    if(file_open_two(&fp1, ACTUAL_FILE, "w", &fp2, TEMP_FILE, "r") == 0){
        while (fread(&p, sizeof(p), 1, fp2)){
            fwrite(&p, sizeof(p), 1, fp1);
        }
        if (count != 0){
            printline();
            printf("%d records deleted successfully.\n", count);
            printline();
        }
        else{
            printline();
            printf("No matching product ID found.\n");
            printline();
        }
    }
    fclose(fp1);
    fclose(fp2);
    return;
}
void delete_by_price()
{
    FILE *fp1,*fp2;
    elect p;
    int price, count = 0;

    if(file_open_two(&fp1, ACTUAL_FILE, "r", &fp2, TEMP_FILE, "w") == 0){
        printf("\nEntre the price to be deleted ");
        scanf("%d", &price);

        while (fread(&p, sizeof(p), 1, fp1)){
            if (price != p.price)
            {
                fwrite(&p, sizeof(p), 1, fp2);
            }
            else{
                count++;
            }
        }
    }
    fclose(fp1);
    fclose(fp2);

    if(file_open_two(&fp1, ACTUAL_FILE, "w", &fp2, TEMP_FILE, "r") == 0){
        while (fread(&p, sizeof(p), 1, fp2)){
            fwrite(&p, sizeof(p), 1, fp1);
        }
        if (count != 0){
            printline();
            printf("%d records deleted successfully.\n", count);
            printline();
        }
        else{
            printline();
            printf("No matching product ID found.\n");
            printline();
        }
    }
    fclose(fp1);
    fclose(fp2);
    return;
}