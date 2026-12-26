#include "bus.h"

// Main function
int main() {
    loadDataFromFile();

    while (1) {
        printf("\n====================================================\n");
        printf("               BUS RESERVATION SYSTEM               \n");
        printf("====================================================\n");
        printf(" 1) View Buses\n");
        printf(" 2) Book the Ticket\n");
        printf(" 3) View / Check Ticket\n");
        printf(" 4) Cancellation\n");
        printf(" 5) Exit\n");
        printf("----------------------------------------------------\n");
        printf("What do you want to do? : ");
        if (scanf("%d", &menuNum) != 1) {
            clearInputBuffer();
            printf("\n--- Invalid choice! Please enter a valid option (1-5). ---\n");
            continue;
        }

        switch (menuNum) {
            case 1:
                View_Buses();
                break;
            case 2:
                Book_the_ticket();
                break;
            case 3:
                checkTicketDetails();
                break;
            case 4:
                cancellation();
                break;
            case 5:
                printf("\n====================================================\n");
                printf("  Thank you for using Bus Reservation System!       \n");
                printf("====================================================\n");
                return 0;
            default:
                printf("\n--- Invalid choice! Please enter a valid option (1-5). ---\n");
        }
    }
    return 0;
}
