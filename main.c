/*********************************************************************************************************
This is to certify that this project is my own work, based on my personal efforts in studying and applying the concepts learned. I have
constructed the functions and their respective algorithms and corresponding code by myself. The program was run, tested, and
debugged by my own efforts. I further certify that I have not copied in part or whole or otherwise plagiarized the work of other
students and/or persons, nor did I employ the use of AI in any part of the deliverable.
John Hayden R. Acosta, DLSU ID# 12504971
*********************************************************************************************************/

#include <stdio.h>
#include <string.h>

#include "variables.h"

#include "file.c"
#include "display.c"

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
    
    // Username and Password Input
    getStrInput(userInput, 50);
    getStrInput(passInput, 50);

    // Check whether the input is valid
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

void signup(string50 username[], string50 password[], int *numOfAcc)
{
    string50 userInput;
    string50 passInput;
    char ch;
    int i;
    int isValid, found;

    scanf("%c", &ch);
    
    /* Username and Password Input */
    // (Username must unique and not empty)
    do {
        getStrInput(userInput, 50);

        found = 0;
        isValid = 0;

        for (i = 0; i < *numOfAcc && found != 1; i++)
        {
            if (strcmp(username[i], userInput) == 0)
            {
                found = 1;
                isValid = 0;
            } else if (strcmp(userInput, "") == 0)
            {
                found = 1;
                isValid = 0;
            }
            {
                isValid = 1;
            }
        }

    } while (isValid != 1);
    
    // (Password must not be empty)
    isValid = 0;
    do {
        getStrInput(passInput, 50);
        if (strcmp(passInput, "") != 0)
        {
            isValid = 1;
        }
    } while (isValid != 1);

    // Copy Input to the Array
    strcpy(username[*numOfAcc], userInput);
    strcpy(password[*numOfAcc], passInput);

    *numOfAcc = *numOfAcc + 1;
    
    // Update the file containing the usernames and passwords
    updateAccounts(username, password, *numOfAcc);

}

void updateRecipeBox()
{
    int choice;
    do {
        // Choices
        printf("[1] - Add Food-Calorie Info");
        printf("[2] - View Food-Calorie Chart");
        printf("[3] - Save Calorie Info");
        printf("[4] - Load Calorie Info");
        printf("[5] - Add Recipe");
        printf("[6] - Modify Recipe");
        printf("[7] - Delete Recipe");
        printf("[8] - List Recipe Titles");
        printf("[9] - Scan Recipes");
        printf("[10] - Search Recipe by Title");
        printf("[11] - Export Recipes");
        printf("[12] - Import Recipes");
        printf("[13] - Return to Main Menu"); 

        printf("\n> ");
        scanf("%d", &choice);

        switch (choice)
        {
        // Add Food-Calorie Info
        case 1:
            break;

        // View Food-Calorie Chart
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            break;
        case 9:
            break;
        case 10:
            break;
        case 11:
            break;
        case 12:
            break;
        case 13:
            break;
        
        default:
            displayError("Invalid Input");
            break;
        }
    } while (choice != 13);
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
        printf("[3] - Accounts Setting\n");
        printf("[4] - Exit\n");

        printf("\n> ");
        scanf("%d", &choice);
        switch (choice)
        {
        // Update Recipe Box
        case 1:      
            // Requires the user to login
            if (login(username, password, numOfAcc))
            {
                updateRecipeBox();
            }   else
            {
                displayError("Invalid username or password");
            }      
            break;

        // Access Recipe Box
        case 2:
            accessRecipeBox();
            break;

        // Accounts
        case 3:
            do {
                printf("[1] - Add Account\n");
                printf("[2] - Remove Account\n");
                printf("[3] - Back\n");
                printf("\n> ");

                scanf("%d", &choice);
                switch (choice)
                {
                // Add Account
                case 1:
                    signup(username, password, &numOfAcc);
                    break;

                // Remove Account
                case 2:
                    break;

                // BACK
                case 3:
                    break;

                // ERROR
                default:
                    displayError("Invalid Input");
                    break;
                }
            } while (choice != 3);
            choice = 0; // Reset
            break; 

        // Exit
        case 4:
            break;
            
        // Error
        default:
            displayError("Invalid Input");
            break;
        }
    } while (choice != 4);

    return 0;
}