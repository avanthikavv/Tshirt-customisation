#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Tshirt
{
    char size[10];
    char color[20];
    char *design;
    char *text;
};

struct date
{
    int dd, mm, yyyy;
};

struct details
{
    char name[30];
    char city[50];
    char loc_address[100];
    struct date dod;
};

float calculateBill(struct Tshirt tshirt)
{
    float base_price = 0.0;
    float color_charge = 0.0;
    float design_charge = 0.0;
    float text_charge = 0.0;
    float delivery_charge = 2.11;   // fixed

    // Base price based on size
    if (strcmp(tshirt.size, "XS") == 0) base_price = 9.99;
    else if (strcmp(tshirt.size, "S") == 0) base_price = 10.99;
    else if (strcmp(tshirt.size, "M") == 0) base_price = 11.99;
    else if (strcmp(tshirt.size, "L") == 0) base_price = 12.99;
    else if (strcmp(tshirt.size, "XL") == 0) base_price = 13.99;
    else if (strcmp(tshirt.size, "XXL") == 0) base_price = 14.99;

    // Premium color charges
    if (strcmp(tshirt.color, "Black") == 0 || strcmp(tshirt.color, "White") == 0)
        color_charge = 1.50;
    else if (strcmp(tshirt.color, "Gold") == 0 || strcmp(tshirt.color, "Silver") == 0)
        color_charge = 3.00;
    else
        color_charge = 1.00;

    // Custom design price
    if (tshirt.design != NULL)
        design_charge = 4.50;

    // Custom text price
    if (tshirt.text != NULL)
        text_charge = 2.00;

    return base_price + color_charge + design_charge + text_charge + delivery_charge;
}


void getSize(char *size)
{
    printf("Enter the size of the T-shirt (XS, S, M, L, XL, XXL): ");
    scanf("%s", size);
}

void getColor(char *color)
{
    printf("Enter the color of the T-shirt: ");
    scanf(" %[^\n]", color);
}

void getDesignAndText(struct Tshirt *tshirt)
{
    int option;

    printf("Do you want to add a custom design? (1 for Yes, 0 for No): ");
    scanf("%d", &option);
    getchar();

    if (option == 1)
    {
        printf("Enter your custom design (max 100 characters): ");
        tshirt->design = (char *)malloc(100);
        scanf(" %[^\n]", tshirt->design);
    }
    else
        tshirt->design = NULL;

    printf("Do you want to add custom text? (1 for Yes, 0 for No): ");
    scanf("%d", &option);
    getchar();

    if (option == 1)
    {
        printf("Enter your custom text (max 100 characters): ");
        tshirt->text = (char *)malloc(100);
        scanf(" %[^\n]", tshirt->text);
    }
    else
        tshirt->text = NULL;
}

void displayTshirtDetails(struct Tshirt tshirt, struct details arr[1])
{
    float total_bill = calculateBill(tshirt);

    printf("\n************* T-Shirt Customization Summary *************\n\n");
    printf("Size: %s\n", tshirt.size);
    printf("Color: %s\n", tshirt.color);

    if (tshirt.design)
        printf("Custom Design: %s\n", tshirt.design);
    else
        printf("No custom design added.\n");

    if (tshirt.text)
        printf("Custom Text: %s\n", tshirt.text);
    else
        printf("No custom text added.\n");

    printf("Delivery Date: %d/%d/%d\n", arr[0].dod.dd, arr[0].dod.mm, arr[0].dod.yyyy);

    printf("\n--- FINAL BILL ---\n");
    printf("Total Amount: $%.2f\n", total_bill);
    printf("(NOTE: Only Cash on Delivery Accepted)\n");
}

void writeToFile(struct Tshirt tshirt, struct details arr[1])
{
    FILE *file = fopen("customisations.txt", "a");
    if (!file)
    {
        printf("Failed to open file.\n");
        exit(1);
    }

    float total = calculateBill(tshirt);

    fprintf(file, "\n************* T-Shirt Customization *************\n");
    fprintf(file, "Name: %s\n", arr[0].name);
    fprintf(file, "City: %s\n", arr[0].city);
    fprintf(file, "Address: %s\n", arr[0].loc_address);
    fprintf(file, "Delivery Date: %d/%d/%d\n",
            arr[0].dod.dd, arr[0].dod.mm, arr[0].dod.yyyy);

    fprintf(file, "Size: %s\n", tshirt.size);
    fprintf(file, "Color: %s\n", tshirt.color);

    if (tshirt.design)
        fprintf(file, "Custom Design: %s\n", tshirt.design);
    else
        fprintf(file, "Custom Design: None\n");

    if (tshirt.text)
        fprintf(file, "Custom Text: %s\n", tshirt.text);
    else
        fprintf(file, "Custom Text: None\n");

    fprintf(file, "TOTAL BILL: $%.2f\n", total);
    fprintf(file, "------------------------------------------------------\n");

    fclose(file);
}

void freeDesignAndText(struct Tshirt *tshirt)
{
    if (tshirt->design) free(tshirt->design);
    if (tshirt->text) free(tshirt->text);
}

void main()
{
    printf("\n************* WELCOME TO AVASTEFF CUSTOMISATIONS ****************\n\n");

    struct Tshirt myTshirt;
    struct details arr[1];

    printf("Enter your name: ");
    scanf(" %[^\n]", arr[0].name);

    printf("Enter your city: ");
    scanf(" %[^\n]", arr[0].city);

    printf("Enter your local address: ");
    scanf(" %[^\n]", arr[0].loc_address);

    printf("Enter expected delivery date (dd mm yyyy): ");
    scanf("%d %d %d", &arr[0].dod.dd, &arr[0].dod.mm, &arr[0].dod.yyyy);

    getSize(myTshirt.size);
    getColor(myTshirt.color);
    getDesignAndText(&myTshirt);

    displayTshirtDetails(myTshirt, arr);
    writeToFile(myTshirt, arr);

    freeDesignAndText(&myTshirt);

    printf("\n** THANK YOU! VISIT US AGAIN **\n");
}
