#include <stdio.h>
#include <string.h>

int main() {
    char usernames[10][30];
    char passwords[10][20];
    int userCount = 0;

    int busNo[5] = {101, 102, 103, 104, 105};
    char sources[5][30] = {"Delhi", "Delhi", "Mumbai", "Chennai", "Kolkata"};
    char destinations[5][30] = {"Jaipur", "Agra", "Pune", "Bangalore", "Patna"};
    int seats[5] = {30, 40, 35, 45, 25};

    int choice;

    while (1) {
        printf("\n<<< BUS RESERVATION SYSTEM >>>\n");
        printf("1. signUp\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            if (userCount >= 10) {
                printf("Registration limit reached (max 10 users).\n");
                continue;
            }

            char uname[30], pass[20];
            printf("Enter username: ");
            scanf("%s", uname);
            printf("Enter password: ");
            scanf("%s", pass);

            
            int exists = 0;
            for (int i = 0; i < userCount; i++) {
                int same = 1;
                for (int j = 0; usernames[i][j] != '\0' || uname[j] != '\0'; j++) {
                    if (usernames[i][j] != uname[j]) {
                        same = 0;
                        break;
                    }
                }
                if (same) {
                    exists = 1;
                    break;
                }
            }

            if (exists) {
                printf(" Username already exists! Try another.\n");
            } else {
                
                int j;
                for (j = 0; uname[j] != '\0'; j++)
                    usernames[userCount][j] = uname[j];
                usernames[userCount][j] = '\0';

                for (j = 0; pass[j] != '\0'; j++)
                    passwords[userCount][j] = pass[j];
                passwords[userCount][j] = '\0';

                userCount++;
                printf(" Registration successful! You can now log in.\n");
            }
        }

        else if (choice == 2) {
            if (userCount == 0) {
                printf("No registered users. Please register first.\n");
                continue;
            }

            char uname[30], pass[20];
            printf("Enter username: ");
            scanf("%s", uname);
            printf("Enter password: ");
            scanf("%s", pass);

            int found = 0;
            for (int i = 0; i < userCount; i++) {
                int matchUser = 1, matchPass = 1;
                for (int j = 0; usernames[i][j] != '\0' || uname[j] != '\0'; j++) {
                    if (usernames[i][j] != uname[j]) {
                        matchUser = 0;
                        break;
                    }
                }
                for (int j = 0; passwords[i][j] != '\0' || pass[j] != '\0'; j++) {
                    if (passwords[i][j] != pass[j]) {
                        matchPass = 0;
                        break;
                    }
                }
                if (matchUser && matchPass) {
                    found = 1;
                    break;
                }
            }

            if (found) {
                printf(" Login successful! Welcome, %s\n", uname);
                int opt;
                do {
                    printf("\n<<< BUS BOOKING MENU >>>\n");
                    printf("1. View Buses\n");
                    printf("2. Book Ticket\n");
                    printf("3. Logout\n");
                    printf("Enter choice: ");
                    scanf("%d", &opt);

                    if (opt == 1) {
                        printf("\nBus No\tSource\t\tDestination\tSeats Available\n");
                        for (int i = 0; i < 5; i++) {
                            printf("%d\t%s\t\t%s\t\t%d\n",
                                   busNo[i], sources[i], destinations[i], seats[i]);
                        }
                    }

                    else if (opt == 2) {
                        int bus, num;
                        printf("\nEnter bus number to book: ");
                        scanf("%d", &bus);
                        printf("Enter number of seats to book: ");
                        scanf("%d", &num);

                        if (num <= 0) {
                            printf("Invalid seat number!\n");
                            continue;
                        }

                        int foundBus = 0;
                        for (int i = 0; i < 5; i++) {
                            if (busNo[i] == bus) {
                                foundBus = 1;
                                if (num > seats[i]) {
                                    printf(" Not enough seats available (only %d left).\n", seats[i]);
                                } else if (num > 10) {
                                    printf(" You cannot book more than 10 seats at a time.\n");
                                } else {
                                    seats[i] -= num;
                                    printf(" Booking successful! %d seats booked on Bus %d.\n", num, bus);
                                }
                                break;
                            }
                        }

                        if (!foundBus)
                            printf(" Invalid bus number.\n");
                    }

                    else if (opt == 3) {
                        printf(" Logged out successfully.\n");
                    }

                    else {
                        printf("Invalid choice!\n");
                    }
                } while (opt != 3);
            } 
            else {
                printf("Invalid username or password.\n");
            }
        }

        else if (choice == 3) {
            printf(" Thank you for using the system!\n");
            break;
        }

        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}