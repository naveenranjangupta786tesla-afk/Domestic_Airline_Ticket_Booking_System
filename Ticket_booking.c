#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define CLASSES 4

char className[CLASSES][20] = {"Economy", "Premium Economy", "Business", "First"};
float classMultiplier[CLASSES] = {1.0, 1.4, 2.2, 3.5};

void line() {
    printf("--------------------------------------------------------------------------------\n");
}

int loadFile(char data[][50], const char *filename) {
    FILE *fp = fopen(filename, "r");
    int count = 0;
    
    if (fp == NULL) {
        printf("ERROR: Cannot open %s\n", filename);
        return 0;
    }
    
    while (count < MAX && fgets(data[count], 50, fp) != NULL) {
        data[count][strcspn(data[count], "\n")] = 0;
        if (strlen(data[count]) > 0) {
            count++;
        }
    }
    fclose(fp);
    return count;
}

int generateFlights(char flights[][200], char src[], char dest[]) {
    char airlines[MAX][50], timings[MAX][50];
    int ac = loadFile(airlines, "airlines.txt");
    int tc = loadFile(timings, "timings.txt");
    
    if (ac == 0 || tc == 0) {
        printf("Flight generation failed (missing data files).\n");
        return 0;
    }
    
    int index = 0;
    int i, t;
    for (i = 0; i < ac && index < MAX; i++) {
        for (t = 0; t < tc && index < MAX; t++) {
            int baseFare = rand() % 2000 + 3500;
            sprintf(flights[index], "%s,%s,%s,%s,%d", airlines[i], src, dest, timings[t], baseFare);
            index++;
        }
    }
    return index;
}

void bookTicket() {
    char states[MAX][50], cities[MAX][50];
    FILE *cf = fopen("cities.txt", "r");
    int cityCount = 0;
    int i;
    
    if (cf == NULL) {
        printf("ERROR: cities.txt not found\n");
        return;
    }
    
    while (cityCount < MAX && fscanf(cf, "%49[^,],%49[^\n]\n", states[cityCount], cities[cityCount]) == 2) {
        cityCount++;
    }
    fclose(cf);
    
    if (cityCount == 0) {
        printf("ERROR: No cities loaded\n");
        return;
    }
    
    line();
    printf("AVAILABLE CITIES\n");
    line();
    for (i = 0; i < cityCount; i++) {
        printf("%2d. %-15s (%s)\n", i + 1, cities[i], states[i]);
    }
    
    int s, d;
    printf("\nSelect Source City: ");
    if (scanf("%d", &s) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    printf("Select Destination City: ");
    if (scanf("%d", &d) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    
    if (s == d || s < 1 || d < 1 || s > cityCount || d > cityCount) {
        printf("Invalid route selection.\n");
        return;
    }
    
    char src[50], dest[50];
    strcpy(src, cities[s - 1]);
    strcpy(dest, cities[d - 1]);
    
    char flights[MAX][200];
    int flightCount = generateFlights(flights, src, dest);
    
    if (flightCount == 0) return;
    
    line();
    printf("FLIGHT COMPARISON (%s -> %s)\n", src, dest);
    line();
    printf("No  Airline          Time     Economy   Premium   Business  First\n");
    line();
    
    float priceTable[MAX][CLASSES];
    char airline[MAX][50];
    char flightTime[20];
    int baseFare;
    int c;
    
    for (i = 0; i < flightCount; i++) {
        char tempSrc[50], tempDest[50];
        sscanf(flights[i], "%49[^,],%49[^,],%49[^,],%19[^,],%d", airline[i], tempSrc, tempDest, flightTime, &baseFare);
        
        printf("%2d  %-16s %-8s", i + 1, airline[i], flightTime);
        for (c = 0; c < CLASSES; c++) {
            priceTable[i][c] = baseFare * classMultiplier[c] * 1.05;
            printf(" %-9.0f", priceTable[i][c]);
        }
        printf("\n");
    }
    
    int choice, cls, pax;
    printf("\nSelect Flight: ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    printf("Select Class (1-4): ");
    if (scanf("%d", &cls) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    cls--;
    printf("Passengers: ");
    if (scanf("%d", &pax) != 1 || pax < 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    
    if (choice < 1 || choice > flightCount || cls < 0 || cls >= CLASSES) {
        printf("Invalid selection.\n");
        return;
    }
    
    char passengerName[100], email[100], phone[20];
    int age;
    
    while (getchar() != '\n');
    
    line();
    printf("PASSENGER DETAILS\n");
    line();
    printf("Enter Passenger Name: ");
    fgets(passengerName, sizeof(passengerName), stdin);
    passengerName[strcspn(passengerName, "\n")] = 0;
    
    printf("Enter Age: ");
    if (scanf("%d", &age) != 1) {
        printf("Invalid age.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    
    printf("Enter Email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = 0;
    
    printf("Enter Phone: ");
    fgets(phone, sizeof(phone), stdin);
    phone[strcspn(phone, "\n")] = 0;
    
    float total = priceTable[choice - 1][cls] * pax;
    int pnr = rand() % 9000 + 1000;
    
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char bookingDate[20];
    strftime(bookingDate, sizeof(bookingDate), "%d-%m-%Y", tm_info);
    
    line();
    printf("BOOKING SUMMARY\n");
    line();
    printf("PNR Number    : %d\n", pnr);
    printf("Passenger     : %s\n", passengerName);
    printf("Age           : %d\n", age);
    printf("Contact       : %s | %s\n", phone, email);
    printf("Airline       : %s\n", airline[choice - 1]);
    printf("Route         : %s -> %s\n", src, dest);
    printf("Class         : %s\n", className[cls]);
    printf("Passengers    : %d\n", pax);
    printf("Booking Date  : %s\n", bookingDate);
    printf("Total Fare    : %.2f\n", total);
    line();
    printf("Confirm Booking (Y/N): ");
    
    char ch;
    scanf(" %c", &ch);
    
    if (ch != 'Y' && ch != 'y') {
        printf("Booking cancelled.\n");
        return;
    }
    
    FILE *bp = fopen("bookings.txt", "a");
    if (bp == NULL) {
        printf("ERROR: Cannot save booking.\n");
        return;
    }
    
    fprintf(bp, "%d|%s|%d|%s|%s|%s|%s-%s|%s|%d|%.2f|%s\n", pnr, passengerName, age, phone, email, airline[choice - 1], src, dest, className[cls], pax, total, bookingDate);
    fclose(bp);
    
    printf("\nBOOKING CONFIRMED!\n");
    printf("Your PNR Number: %d\n", pnr);
    printf("Please save this number for future reference.\n");
}

void viewYourTicket() {
    int searchPnr;
    printf("\nEnter your PNR Number: ");
    if (scanf("%d", &searchPnr) != 1) {
        printf("Invalid PNR.\n");
        while (getchar() != '\n');
        return;
    }
    
    FILE *fp = fopen("bookings.txt", "r");
    if (fp == NULL) {
        printf("No bookings found.\n");
        return;
    }
    
    char data[300];
    int found = 0;
    
    while (fgets(data, sizeof(data), fp) != NULL) {
        int pnr, age, pax;
        char name[100], phone[20], email[100], airlineName[50];
        char route[100], classType[30], date[20];
        float fare;
        
        if (sscanf(data, "%d|%99[^|]|%d|%19[^|]|%99[^|]|%49[^|]|%99[^|]|%29[^|]|%d|%f|%19[^\n]", &pnr, name, &age, phone, email, airlineName, route, classType, &pax, &fare, date) == 11) {
            if (pnr == searchPnr) {
                found = 1;
                line();
                printf("                        E-TICKET\n");
                line();
                printf("PNR Number        : %d\n", pnr);
                printf("Passenger Name    : %s\n", name);
                printf("Age               : %d years\n", age);
                printf("Contact Number    : %s\n", phone);
                printf("Email             : %s\n", email);
                line();
                printf("Airline           : %s\n", airlineName);
                printf("Route             : %s\n", route);
                printf("Class             : %s\n", classType);
                printf("Number of Seats   : %d\n", pax);
                printf("Booking Date      : %s\n", date);
                printf("Total Fare        : %.2f\n", fare);
                line();
                printf("Status            : CONFIRMED\n");
                line();
                printf("Please carry a valid ID proof during travel.\n");
                line();
                break;
            }
        }
    }
    
    fclose(fp);
    
    if (!found) {
        printf("No ticket found with PNR: %d\n", searchPnr);
    }
}

void viewBookings() {
    FILE *fp = fopen("bookings.txt", "r");
    char data[300];
    
    if (fp == NULL) {
        printf("No bookings found.\n");
        return;
    }
    
    line();
    printf("ALL BOOKING RECORDS\n");
    line();
    printf("%-6s %-20s %-20s %-20s %-10s\n", "PNR", "Passenger", "Route", "Class", "Fare");
    line();
    
    while (fgets(data, sizeof(data), fp) != NULL) {
        int pnr, age, pax;
        char name[100], phone[20], email[100], airlineName[50];
        char route[100], classType[30], date[20];
        float fare;
        
        if (sscanf(data, "%d|%99[^|]|%d|%19[^|]|%99[^|]|%49[^|]|%99[^|]|%29[^|]|%d|%f|%19[^\n]", &pnr, name, &age, phone, email, airlineName, route, classType, &pax, &fare, date) == 11) {
            printf("%-6d %-20s %-20s %-20s %.2f\n", pnr, name, route, classType, fare);
        }
    }
    fclose(fp);
    line();
}

int main() {
    srand(time(NULL));
    int ch;
    
    while (1) {
        line();
        printf("          DOMESTIC AIRLINE BOOKING SYSTEM\n");
        line();
        printf("1. Book Ticket\n");
        printf("2. View Your Ticket\n");
        printf("3. View All Bookings\n");
        printf("4. Exit\n");
        line();
        printf("Enter choice: ");
        
        if (scanf("%d", &ch) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        
        if (ch == 1) {
            bookTicket();
        } else if (ch == 2) {
            viewYourTicket();
        } else if (ch == 3) {
            viewBookings();
        } else if (ch == 4) {
            line();
            printf("Thank you for using our service!\n");
            line();
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}