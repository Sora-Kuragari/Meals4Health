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
#include "functions.c"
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
    printf("Username: ");
    getStrInput(userInput, 50);
    printf("Password: ");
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

void updateRecipeBox(recipesType recipesList)
{
    int choice;
    char buffer;
    do {
        displayBreaker();
        printf("[ Update Recipe Box ]");
        // Choices
        printf("[1] - Add Food-Calorie Info\n");
        printf("[2] - View Food-Calorie Chart\n");
        printf("[3] - Save Calorie Info\n");
        printf("[4] - Load Calorie Info\n");
        printf("[5] - Add Recipe\n");
        printf("[6] - Modify Recipe\n");
        printf("[7] - Delete Recipe\n");
        printf("[8] - List Recipe Titles\n");
        printf("[9] - Scan Recipes\n");
        printf("[10] - Search Recipe by Title\n");
        printf("[11] - Export Recipes\n");
        printf("[12] - Import Recipes\n");
        printf("[13] - Return to Main Menu\n"); 

        printf("\n> ");
        scanf("%d", &choice);

        scanf("%c", &buffer);

        switch (choice)
        {
        // Add Food-Calorie Info
        case 1:
            AddFoodCalorieInfo();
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

void accessRecipeBox(recipesType recipesList)
{
    int choice;
    do {
        displayBreaker();
        printf("[ Access Recipe Box ]");

        // Choices
        printf("[1] - Import Recipes\n");
        printf("[2] - List Recipe Titles\n");
        printf("[3] - Scan Recipes\n");
        printf("[4] - Search Recipe by Title\n");
        printf("[5] - Generate Shopping List\n");
        printf("[6] - Scan Recipes by Ingredient\n");
        printf("[7] - Recommend Menu\n");
        printf("[8] - Return to Main Menu\n"); 

        printf("\n> ");
        scanf("%d", &choice);

        switch (choice)
        {
        // Import Recipes
        case 1:
            break;

        // List Recipe Titles
        case 2:
            break;

        // Scan Recipes
        case 3:
            break;

        // Search Recipe by Titles
        case 4:
            break;
        
        // Generate Shopping List
        case 5:
            break;

        // Scan Recipes by Ingredient
        case 6:
            break;

        // Recommend Menu
        case 7:
            break;

        // Back to Main Menu
        case 8:
            break;
        
        default:
            displayError("Invalid Input");
            break;
        }
    } while (choice != 8);
}

int main()
{
    // Variables
    int choice;
    int numOfAcc;
    string50 username[20];
    string50 password[20];

    recipesType recipesList;

    numOfAcc = getAccounts(username, password);

    do {
        displayBreaker();
        printf("[ MAIN MENU ]\n\n");

        printf("[1] - Update Recipe Box\n");
        printf("[2] - Access Recipe Box\n");
        printf("[3] - Account Settings\n");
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
                displayBreaker();
                updateRecipeBox(recipesList);
            }   else
            {
                displayError("Invalid username or password");
            }      
            break;

        // Access Recipe Box
        case 2:
            accessRecipeBox(recipesList);
            break;

        // Accounts
        case 3:
            do {
                numOfAcc = getAccounts(username, password);

                displayBreaker();                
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