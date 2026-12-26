#include "bus.h"

// Global variable definitions
int menuNum, dateNum, selectedBusNum, passengerCount = 0;
int pay, x, i;
char conform;
char date[3][15] = {"15-10-2026", "16-10-2026", "17-10-2026"};
struct passenger p[32];

// Array of 15 Buses with diverse timings and bidirectional routes
struct bus buses[15] = {
    // Route 1: Anand & Vadodara (Both ways) with different timings
    {100, "Anand", "Vadodara", "08:00 AM", 71, 28, {0}},
    {101, "Anand", "Vadodara", "01:00 PM", 71, 28, {0}},
    {102, "Vadodara", "Anand", "10:00 AM", 71, 28, {0}},
    {103, "Vadodara", "Anand", "03:30 PM", 71, 28, {0}},
    {104, "Anand", "Vadodara", "07:00 PM", 71, 28, {0}},

    // Route 2: Anand & Ahmedabad (Both ways) with different timings
    {105, "Anand", "Ahmedabad", "09:00 AM", 120, 28, {0}},
    {106, "Anand", "Ahmedabad", "02:00 PM", 120, 28, {0}},
    {107, "Ahmedabad", "Anand", "11:00 AM", 120, 28, {0}},
    {108, "Ahmedabad", "Anand", "04:00 PM", 120, 28, {0}},
    {109, "Ahmedabad", "Anand", "07:30 PM", 120, 28, {0}},

    // Route 3: Vadodara & Surat (Both ways) with different timings
    {110, "Vadodara", "Surat", "08:00 AM", 250, 28, {0}},
    {111, "Vadodara", "Surat", "12:00 PM", 250, 28, {0}},
    {112, "Surat", "Vadodara", "10:00 AM", 250, 28, {0}},
    {113, "Surat", "Vadodara", "03:00 PM", 250, 28, {0}},
    {114, "Surat", "Vadodara", "06:00 PM", 250, 28, {0}}
};

// Helper function to clear leftover characters from input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//===========================================================
// File handling functions (Fixed file reading/writing errors)
//===========================================================

void loadDataFromFile() {
    FILE *busFile = fopen("buses.txt", "r");
    if (busFile != NULL) {
        for (int b = 0; b < 15; b++) {
            if (fscanf(busFile, "%d %d", &buses[b].availableSeats, &buses[b].price) == 2) {
                for (int s = 1; s <= 32; s++) {
                    fscanf(busFile, "%d", &buses[b].seatStatus[s]);
                }
            }
        }
        fclose(busFile);
    } else {
        // If file does not exist, initialize default demo seats and save
        initializeBusSeats();
        saveDataToFile();
    }

    FILE *passFile = fopen("passengers.txt", "r");
    if (passFile != NULL) {
        if (fscanf(passFile, "%d", &passengerCount) == 1) {
            for (int idx = 0; idx < passengerCount; idx++) {
                fscanf(passFile, " %49[^\n]", p[idx].name);
                fscanf(passFile, "%7s %d %d %d %14s %14s",
                       p[idx].gender,
                       &p[idx].age,
                       &p[idx].busNum,
                       &p[idx].seatNum,
                       p[idx].ticketNumber,
                       p[idx].date);
            }
        }
        fclose(passFile);
    }
}

void saveDataToFile() {
    FILE *busFile = fopen("buses.txt", "w");
    if (busFile != NULL) {
        for (int b = 0; b < 15; b++) {
            // Corrected: writing availableSeats (integer value), not pointer to array
            fprintf(busFile, "%d %d\n", buses[b].availableSeats, buses[b].price);
            for (int s = 1; s <= 32; s++) {
                fprintf(busFile, "%d ", buses[b].seatStatus[s]);
            }
            fprintf(busFile, "\n");
        }
        fclose(busFile);
    }

    FILE *passFile = fopen("passengers.txt", "w");
    if (passFile != NULL) {
        fprintf(passFile, "%d\n", passengerCount);
        for (int idx = 0; idx < passengerCount; idx++) {
            fprintf(passFile, "%s\n%s %d %d %d %s %s\n",
                    p[idx].name,
                    p[idx].gender,
                    p[idx].age,
                    p[idx].busNum,
                    p[idx].seatNum,
                    p[idx].ticketNumber,
                    p[idx].date);
        }
        fclose(passFile);
    }
}

// Pre-book demo seats (2, 7, 14, 23) cleanly on fresh startup
void initializeBusSeats() {
    int preBookedSeats[] = {2, 7, 14, 23};
    int numPreBooked = 4;

    for (int b = 0; b < 15; b++) {
        for (int s = 1; s <= 32; s++) {
            buses[b].seatStatus[s] = 0;
        }
        for (int j = 0; j < numPreBooked; j++) {
            int seat = preBookedSeats[j];
            buses[b].seatStatus[seat] = 1;
        }
        buses[b].availableSeats = 32 - numPreBooked; // 28 available seats
    }
}

// Function to display seats with clean alignment
void displaySeatLayout(int busIndex) {
    printf("\n--------------------------------------------------------------------\n");
    printf("                  SEAT AVAILABILITY (Bus %d)                        \n", buses[busIndex].busNum);
    printf("--------------------------------------------------------------------\n");

    for (int r = 0; r < 8; r++) {
        int s1 = r * 4 + 1; // Window
        int s2 = r * 4 + 2; // Aisle
        int s3 = r * 4 + 3; // Aisle
        int s4 = r * 4 + 4; // Window

        char *s1Status = (buses[busIndex].seatStatus[s1] == 1) ? "Booked" : "Available";
        char *s2Status = (buses[busIndex].seatStatus[s2] == 1) ? "Booked" : "Available";
        char *s3Status = (buses[busIndex].seatStatus[s3] == 1) ? "Booked" : "Available";
        char *s4Status = (buses[busIndex].seatStatus[s4] == 1) ? "Booked" : "Available";

        printf(" %-2dW[%-9s]   %-2dA[%-9s]  |  %-2dA[%-9s]   %-2dW[%-9s]\n",
               s1, s1Status, s2, s2Status, s3, s3Status, s4, s4Status);
    }
    printf("--------------------------------------------------------------------\n");
}

// Function to generate the formatted ticket
void generateTicket(int n, int busIndex) {
    int seatNum = p[n].seatNum;
    char *seatType = ((seatNum - 1) % 4 == 0 || (seatNum - 1) % 4 == 3) ? "Window" : "Aisle";

    sprintf(p[n].ticketNumber, "%d-S-%d", p[n].busNum, seatNum);
    strcpy(p[n].date, date[dateNum - 1]);

    if(p[n].gender == 'm'|| p[n].gender == 'M'){

    printf("\n----------------------------------------------------\n");
    printf("                    BUS TICKET                      \n");
    printf("----------------------------------------------------\n");
    printf(" Ticket Number : %s\n", p[n].ticketNumber);
    printf(" Passenger Name: %s\n", p[n].name);
    printf(" Gender        : Male\n");
    printf(" Age           : %d\n", p[n].age);
    printf(" Bus Number    : %d\n", p[n].busNum);
    printf(" Route         : %s to %s\n", buses[busIndex].departure, buses[busIndex].arrival);
    printf(" Departure Time: %s\n", buses[busIndex].time);
    printf(" Travel Date   : %s\n", p[n].date);
    printf(" Seat Number   : S-%d (%s)\n", seatNum, seatType);
    printf(" Price Paid    : %d/- Rupees\n", buses[busIndex].price);
    printf("----------------------------------------------------\n");
}

if(p[n].gender == 'f'||p[n].gender == 'F'){

    printf("\n----------------------------------------------------\n");
    printf("                    BUS TICKET                      \n");
    printf("----------------------------------------------------\n");
    printf(" Ticket Number : %s\n", p[n].ticketNumber);
    printf(" Passenger Name: %s\n", p[n].name);
    printf(" Gender        : Female\n");
    printf(" Age           : %d\n", p[n].age);
    printf(" Bus Number    : %d\n", p[n].busNum);
    printf(" Route         : %s to %s\n", buses[busIndex].departure, buses[busIndex].arrival);
    printf(" Departure Time: %s\n", buses[busIndex].time);
    printf(" Travel Date   : %s\n", p[n].date);
    printf(" Seat Number   : S-%d (%s)\n", seatNum, seatType);
    printf(" Price Paid    : %d/- Rupees\n", buses[busIndex].price);
    printf("----------------------------------------------------\n");
}
}


// View / Check Ticket Option (Ticket inquiry feature)
void checkTicketDetails() {
    if (passengerCount == 0) {
        printf("\n----------------------------------------------------\n");
        printf("           No tickets booked yet!                   \n");
        printf("----------------------------------------------------\n");
        return;
    }

    char searchTicket[20];
    printf("\n----------------------------------------------------\n");
    printf("                CHECK TICKET DETAILS                \n");
    printf("----------------------------------------------------\n");
    printf("Enter Ticket Number (e.g. 100-S-5): ");
    scanf("%19s", searchTicket);

    int found = -1;
    for (int idx = 0; idx < passengerCount; idx++) {
        if (strcmp(p[idx].ticketNumber, searchTicket) == 0) {
            found = idx;
            break;
        }
    }

    if (found != -1) {
        int busIndex = -1;
        for (int b = 0; b < 15; b++) {
            if (buses[b].busNum == p[found].busNum) {
                busIndex = b;
                break;
            }
        }
        int seatNum = p[found].seatNum;
        char *seatType = ((seatNum - 1) % 4 == 0 || (seatNum - 1) % 4 == 3) ? "Window" : "Aisle";

        printf("\n----------------------------------------------------\n");
        printf("                    BUS TICKET                      \n");
        printf("----------------------------------------------------\n");
        printf(" Ticket Number : %s\n", p[found].ticketNumber);
        printf(" Passenger Name: %s\n", p[found].name);
        printf(" Gender        : %s\n", p[found].gender);
        printf(" Age           : %d\n", p[found].age);
        printf(" Bus Number    : %d\n", p[found].busNum);
        if (busIndex != -1) {
            printf(" Route         : %s to %s\n", buses[busIndex].departure, buses[busIndex].arrival);
            printf(" Departure Time: %s\n", buses[busIndex].time);
            printf(" Price Paid    : %d/- Rupees\n", buses[busIndex].price);
        }
        printf(" Travel Date   : %s\n", p[found].date);
        printf(" Seat Number   : S-%d (%s)\n", seatNum, seatType);
        printf(" Status        : Confirmed\n");
        printf("----------------------------------------------------\n");
    } else {
        printf("\n----------------------------------------------------\n");
        printf("--- Ticket '%s' not found! ---\n", searchTicket);
        printf("----------------------------------------------------\n");
    }
}

// Function to handle payment options (UPI, Card, or Exit)
int processPayment(int busNum) {
    int ticketPrice = 0;
    int payChoice;

    for (int b = 0; b < 15; b++) {
        if (buses[b].busNum == busNum) {
            ticketPrice = buses[b].price;
            break;
        }
    }
    printf("\n----------------------------------------------------\n");
    printf("You have to pay %d/- Rupees.\n", ticketPrice);
    printf("Select Payment Method:\n");
    printf("1) UPI\n");
    printf("2) Card\n");
    printf("3) Exit / Cancel Payment\n");
    printf("Enter your choice (1-3): ");
    if (scanf("%d", &payChoice) != 1) {
        clearInputBuffer();
        printf("\n--- Invalid payment choice! ---\n");
        return 0;
    }

    if (payChoice == 1) {
        printf("\n----------------------------------------------------\n");
        printf("--- Payment Successful via UPI! ---\n");
        return 1;
    } else if (payChoice == 2) {
        printf("\n----------------------------------------------------\n");
        printf("--- Payment Successful via Card! ---\n");
        return 1;
    } else {
        printf("\n----------------------------------------------------\n");
        printf("--- Payment Cancelled / Exited. ---\n");
        return 0;
    }
}

// Function to read passenger personal details
void readPassenger(void) {
    printf("\n----------------------------------------------------\n");
    printf("             PASSENGER PERSONAL DETAILS             \n");
    printf("----------------------------------------------------\n");
    printf("Enter your Name   : ");
    scanf(" %49[^\n]", p[passengerCount].name);
    printf("Enter your Gender : ");
    scanf("%c", p[passengerCount].gender);
    printf("Enter your Age    : ");
    scanf("%d", &p[passengerCount].age);

    p[passengerCount].busNum = selectedBusNum;
    printf("\n--- Details saved successfully! ---\n");
}

// Function to display available travel dates
void BusSchedule() {
    printf("\n----------------------------------------------------\n");
    printf("                  AVAILABLE DATES                   \n");
    printf("----------------------------------------------------\n");
    printf("1) %s\n", date[0]);
    printf("2) %s\n", date[1]);
    printf("3) %s\n", date[2]);
    printf("----------------------------------------------------\n");
}

// Function to view buses based on selected date
void View_Buses() {
    BusSchedule();

    printf("Enter the number of date (1-3): ");
    if (scanf("%d", &dateNum) != 1) {
        clearInputBuffer();
        printf("\n--- Invalid date number! ---\n");
        return;
    }

    switch (dateNum) {
        case 1: route_1(); break;
        case 2: route_2(); break;
        case 3: route_3(); break;
        default: printf("\n--- Invalid date number! ---\n");
    }
}

// Route 1: Anand & Vadodara (Both ways) - buses 0 to 4
void route_1() {
    printf("\n--------------------------------------------------------------------\n");
    printf("       AVAILABLE BUSES (ANAND <-> VADODARA) - %s       \n", date[0]);
    printf("--------------------------------------------------------------------\n");
    printf("Bus No   Departure      Arrival        Time       Price    Seats    \n");
    printf("--------------------------------------------------------------------\n");
    for (int b = 0; b < 5; b++) {
        // Corrected: buses[b].price is passed, not &buses[b].price
        printf("%-8d %-14s %-14s %-10s %d/-    %d/32\n",
               buses[b].busNum, buses[b].departure, buses[b].arrival,
               buses[b].time, buses[b].price, buses[b].availableSeats);
    }
    printf("--------------------------------------------------------------------\n");
}

// Route 2: Anand & Ahmedabad (Both ways) - buses 5 to 9
void route_2() {
    printf("\n--------------------------------------------------------------------\n");
    printf("       AVAILABLE BUSES (ANAND <-> AHMEDABAD) - %s      \n", date[1]);
    printf("--------------------------------------------------------------------\n");
    printf("Bus No   Departure      Arrival        Time       Price    Seats    \n");
    printf("--------------------------------------------------------------------\n");
    for (int b = 5; b < 10; b++) {
        printf("%-8d %-14s %-14s %-10s %d/-   %d/32\n",
               buses[b].busNum, buses[b].departure, buses[b].arrival,
               buses[b].time, buses[b].price, buses[b].availableSeats);
    }
    printf("--------------------------------------------------------------------\n");
}

// Route 3: Vadodara & Surat (Both ways) - buses 10 to 14
void route_3() {
    printf("\n--------------------------------------------------------------------\n");
    printf("       AVAILABLE BUSES (VADODARA <-> SURAT) - %s       \n", date[2]);
    printf("--------------------------------------------------------------------\n");
    printf("Bus No   Departure      Arrival        Time       Price    Seats    \n");
    printf("--------------------------------------------------------------------\n");
    for (int b = 10; b < 15; b++) {
        printf("%-8d %-14s %-14s %-10s %d/-   %d/32\n",
               buses[b].busNum, buses[b].departure, buses[b].arrival,
               buses[b].time, buses[b].price, buses[b].availableSeats);
    }
    printf("--------------------------------------------------------------------\n");
}

// Function to handle ticket booking
void Book_the_ticket() {
    if (passengerCount >= 32) {
        printf("\n--- Sorry, maximum passenger limit reached! ---\n");
        return;
    }

    View_Buses();
    if (dateNum < 1 || dateNum > 3) return;

    printf("Enter Bus Number: ");
    if (scanf("%d", &selectedBusNum) != 1) {
        clearInputBuffer();
        printf("\n--- Invalid Bus Number! ---\n");
        return;
    }

    int busIndex = -1;
    for (int b = 0; b < 15; b++) {
        if (buses[b].busNum == selectedBusNum) {
            busIndex = b;
            break;
        }
    }

    if (busIndex == -1) {
        printf("\n--- Invalid Bus Number! ---\n");
        return;
    }

    if (buses[busIndex].availableSeats <= 0) {
        printf("\n--- Sorry, no seats available on this bus! ---\n");
        return;
    }

    displaySeatLayout(busIndex);

    int chosenSeat;
    while (1) {
        printf("Enter seat number to book (1-32): ");
        if (scanf("%d", &chosenSeat) != 1) {
            clearInputBuffer();
            printf("\n--- Invalid input! Please enter a number (1-32). ---\n");
            continue;
        }

        if (chosenSeat < 1 || chosenSeat > 32) {
            printf("\n--- Invalid seat number! Please choose between 1 and 32. ---\n");
        } else if (buses[busIndex].seatStatus[chosenSeat] == 1) {
            printf("\n--- Seat %d is already Booked! Please select an Available seat. ---\n", chosenSeat);
        } else {
            break;
        }
    }

    p[passengerCount].seatNum = chosenSeat;
    readPassenger();

    char confirmBooking;
    printf("\nConfirm ticket booking? (Y/N): ");
    scanf(" %c", &confirmBooking);

    if (confirmBooking == 'y' || confirmBooking == 'Y') {
        if (processPayment(selectedBusNum)) {
            buses[busIndex].seatStatus[chosenSeat] = 1;
            buses[busIndex].availableSeats--;
            generateTicket(passengerCount, busIndex);
            passengerCount++;
            saveDataToFile();
            printf("\n------ Thank you for booking! ------\n");
        } else {
            printf("\n--- Booking Cancelled during payment. ---\n");
        }
    } else {
        printf("\n--- Booking Cancelled by user. ---\n");
    }
}

// Function to handle ticket cancellation
void cancellation(void) {
    if (passengerCount == 0) {
        printf("\n----------------------------------------------------\n");
        printf("No active bookings found to cancel.\n");
        printf("----------------------------------------------------\n");
        return;
    }

    char searchTicket[20];
    printf("\n----------------------------------------------------\n");
    printf("                 CANCELLATION PORTAL                \n");
    printf("----------------------------------------------------\n");
    printf("Enter Ticket Number (e.g., 100-S-5): ");
    scanf("%19s", searchTicket);

    int foundIndex = -1;
    for (int idx = 0; idx < passengerCount; idx++) {
        if (strcmp(p[idx].ticketNumber, searchTicket) == 0) {
            foundIndex = idx;
            break;
        }
    }

    if (foundIndex != -1) {
        int bNum = p[foundIndex].busNum;
        int sNum = p[foundIndex].seatNum;

        // Restore seat status back to Available
        for (int b = 0; b < 15; b++) {
            if (buses[b].busNum == bNum) {
                buses[b].availableSeats++;
                buses[b].seatStatus[sNum] = 0;
                break;
            }
        }

        printf("\n----------------------------------------------------\n");
        printf("Ticket %s for %s cancelled successfully.\n", p[foundIndex].ticketNumber, p[foundIndex].name);
        printf("----------------------------------------------------\n");

        for (int idx = foundIndex; idx < passengerCount - 1; idx++) {
            p[idx] = p[idx + 1];
        }
        passengerCount--;
        saveDataToFile();
    } else {
        printf("\n----------------------------------------------------\n");
        printf("--- Ticket Number not found! ---\n");
        printf("----------------------------------------------------\n");
    }
}
