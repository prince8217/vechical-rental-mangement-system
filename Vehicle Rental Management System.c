#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Vehicle {
    int id;
    char name[50];
    float rent;
    int available;
};
struct Vehicle v;
void addVehicle();
void viewVehicles();
void rentVehicle();
void returnVehicle();
int main() {
    int choice;
    while (1) {
        printf("\n--- Vehicle Rental Management System ---\n");
        printf("1. Add Vehicle\n");
        printf("2. View Vehicles\n");
        printf("3. Rent Vehicle\n");
        printf("4. Return Vehicle\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addVehicle(); break;
            case 2: viewVehicles(); break;
            case 3: rentVehicle(); break;
            case 4: returnVehicle(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}
void addVehicle() {
    FILE *fp = fopen("vehicles.txt", "a");
    printf("Enter Vehicle ID: ");
    scanf("%d", &v.id);
    printf("Enter Vehicle Name: ");
    scanf("%s", v.name);
    printf("Enter Rent per Day: ");
    scanf("%f", &v.rent);
    v.available = 1;
    fwrite(&v, sizeof(v), 1, fp);
    fclose(fp);
    printf("Vehicle added successfully!\n");
}
void viewVehicles() {
    FILE *fp = fopen("vehicles.txt", "r");
    printf("\nID\tName\tRent\tStatus\n");
    while (fread(&v, sizeof(v), 1, fp)) {
        printf("%d\t%s\t%.2f\t%s\n", v.id, v.name, v.rent,
               v.available ? "Available" : "Rented");
    }
    fclose(fp);
}
void rentVehicle() {
    FILE *fp = fopen("vehicles.txt", "r+");
    int id, found = 0;
    printf("Enter Vehicle ID to rent: ");
    scanf("%d", &id);
    while (fread(&v, sizeof(v), 1, fp)) {
        if (v.id == id && v.available == 1) {
            v.available = 0;
            fseek(fp, -sizeof(v), SEEK_CUR);
            fwrite(&v, sizeof(v), 1, fp);
            printf("Vehicle rented successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Vehicle not available!\n");
    fclose(fp);
}
void returnVehicle() {
    FILE *fp = fopen("vehicles.txt", "r+");
    int id, found = 0;
    printf("Enter Vehicle ID to return: ");
    scanf("%d", &id);
    while (fread(&v, sizeof(v), 1, fp)) {
        if (v.id == id && v.available == 0) {
            v.available = 1;
            fseek(fp, -sizeof(v), SEEK_CUR);
            fwrite(&v, sizeof(v), 1, fp);
            printf("Vehicle returned successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Invalid Vehicle ID or Vehicle already available!\n");
    fclose(fp);
}
