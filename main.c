#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "variables.h"

#include "file.c"
#include "display.c"

/* FUNCTIONS */

/*
This function will make the user input and verify whether the username and password is valid.
@return 0 - Invalid, 1 - Valid
*/
int login(string50 username[], string50 password[], int numOfAcc)
{
    int isValid = 0;
    string50 userInput;
    string50 passInput;
    char ch;
    int i;

    scanf("%c", &ch);
    
    // Username Input
    i = 0;
    do {
        scanf("%c", &ch);
        userInput[i] = ch;
        i++;
    } while (ch != '\n' && i < 50);
    userInput[i-1] = '\0';  // Replace the \n with \0

    // Password Input
    i = 0;
    do {
        scanf("%c", &ch);
        passInput[i] = ch;
        i++;
    } while (ch != '\n' && i < 50);
    passInput[i-1] = '\0';  // Replace the \n with \0

    printf("Username: %s", userInput);
    printf("Password: %s", passInput);
    printf("Username: %s", username[0]);
    printf("Password: %s", password[0]);

    i = 0;
    do {
        if (strcmp(username[i], userInput) == 0 && strcmp(password[i], passInput) == 0)
        {
            isValid = 1;
        }
        i++;
    } while (i < numOfAcc && isValid != 1);

    return isValid;
}

void updateRecipeBox()
{

}

void accessRecipeBox()
{
    
}

int main()
{
    int choice;

    int numOfAcc;
    string50 username[20];
    string50 password[20];

    numOfAcc = getAccounts(username, password);

    do {
        printf("[1] - Update Recipe Box\n");
        printf("[2] - Access Recipe Box\n");
        printf("[3] - Exit\n");

        printf("\n> ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            if (login(username, password, numOfAcc))
            {
                updateRecipeBox();
            }   else
            {
                displayError("Account Invalid / Not Found");
            }
            
            break;
        case 2:
            accessRecipeBox();
            break;
        case 3:
            break;        
        default:
            displayError("Invalid Input");
            break;
        }
    } while (choice != 3);

    return 0;
}