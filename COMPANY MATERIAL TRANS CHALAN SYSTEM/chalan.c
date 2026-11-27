#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    
    // Declaration of character arrays and integers to store chalan and material details
    char company_name[20];
    char filename[50];
    int challan_no = 1; // Default chalan number starting from 1
    char to[10000];
    char dept_name[100];
    char remark[200];


    char VEHICLE_NO[100];
    char driver_name[30];

    char item_code[100];
    char item_name[50];
    int quantity;

    float Rate_per_item;

    char GST[50];

    float Total_Amount;
    char description[1000];

    char Status[50];
    char Signatures[50];
  
    
   

    // File pointers for handling chalan records and keeping track of the last chalan number
    FILE *fptr;
    FILE *num_file;

    // === STEP 1: READ LAST USED CHALAN NUMBER FROM FILE ===
    num_file = fopen("LAST_CHALLAN.txt", "r");
    if (num_file != NULL) {
        fscanf(num_file, "%d", &challan_no); // Read the existing number from the file
        challan_no++; // Automatically increment the chalan number by 1
        fclose(num_file); // Close the number file after reading
    }

    // Header message for the console UI
    printf("SPINK SOFTECH PVT LTD MATERIAL CHALLAN GENERATOR\n");
    printf("\n=================================================\n");
  
    // === STEP 2: USER INPUT PHASE ===
    printf("challan num is:%d\n",challan_no);

    printf("enter send to this item campany name & address:\n");
    scanf(" %[^\n]",to);

    printf("Enter the name of the department where this is being sent:\n");
    scanf(" %[^\n]",dept_name);

    printf("enter why send this item enter resoan:\n");
    scanf(" %[^\n]",remark);

   
    printf("Enter vehicle no:\n ");
    scanf(" %[^\n]",VEHICLE_NO);

    printf("enter driver name:\n");
    scanf(" %[^\n]",driver_name);


   printf("enter item code:\n");
   scanf(" %[^\n]",item_code);

   printf("enter item name:\n");
   scanf(" %[^\n]",item_name);

   printf("enter  quantity :\n");
   scanf(" %d",&quantity);

   printf("enter rate per unit:\n");
   scanf(" %f",&Rate_per_item);


   printf(" enter GST no:\n");    
   scanf(" %[^\n]",GST);

   printf(" enter total amount of item:\n");
   scanf(" %f",&Total_Amount);

   printf("enter description:\n");
   scanf(" %[^\n]",description);

   printf("enter Status:\n");
   scanf(" %[^\n]",Status);

   printf("challan aprovel sign:\n");
   scanf(" %[^\n]",Signatures);



    // === STEP 3: OPEN MAIN CHALAN FILE IN APPEND MODE ===
   sprintf(filename, "challan_%d.txt", challan_no);
fptr = fopen(filename, "w");

    // Safety check to verify if the file opened successfully
    if (fptr == NULL) {
        printf("\n❌ Error:file is not found !\n");
        return 1;
    }
    
    // === STEP 4: WRITE FORMATTED CHALAN DETAILS TO THE FILE ==
   // === STEP 4: WRITE FORMATTED CHALAN DETAILS TO THE FILE ===
    fprintf(fptr, "====================================================================================\n");
    fprintf(fptr, "                        COMPANY MATERIAL GATE PASS (RGP)   \n");
    fprintf(fptr, "====================================================================================\n");
    fprintf(fptr, "                                                             CHALLAN NO : %d\n", challan_no);
    fprintf(fptr, "   TO:\n"); 
    fprintf(fptr, "   %s\n\n", to);
    fprintf(fptr, "   DEPT NAME : %s\n\n", dept_name);
    fprintf(fptr, "   REMARK    : %-30s VEHICLE NO   : %s\n", remark, VEHICLE_NO);
    fprintf(fptr, "                                              DRIVER NAME  : %s\n", driver_name);
    fprintf(fptr, "                                              ITEM CODE    : %s\n", item_code);
    fprintf(fptr, "                                              ITEM NAME    : %s\n", item_name);
    fprintf(fptr, "                                              QTY          : %d\n", quantity);
    fprintf(fptr, "                                              RATE PER QTY : %.2f\n", Rate_per_item);
    fprintf(fptr, "                                              GST NO       : %s\n", GST);
    fprintf(fptr, "                                              TOTAL VALUE  : %.2f\n\n", Total_Amount);
    fprintf(fptr, "   DESCRIPTION : %-35s challan aprovel sign: %s\n", description, Signatures);
    fprintf(fptr, "====================================================================================\n\n");
    // Close the main chalan log file
    fclose(fptr);

    // === STEP 5: UPDATE THE NEW CHALAN NUMBER IN THE TRACKING FILE ===
    num_file = fopen("LAST_CHALLAN.txt", "w");
    if (num_file != NULL) {
        fprintf(num_file, "%d", challan_no); // Save the incremented number for the next run
        fclose(num_file); // Close the number file after writing
    }

    // Success confirmation message for the user
    printf("\n Success: challan successfully generated\n");
    getchar();
    getchar();

    return 0;
}