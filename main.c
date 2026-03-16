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
#include "functions.c"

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
    int isValid = 0;

    scanf("%c", &ch);
    
    /* Username and Password Input */
    // (Username must unique and not empty)
    do {
        printf("Username: ");
        getStrInput(userInput, 50);

        i = 0;
        do
        {
            if (strcmp(userInput, "") == 0)
            {
                displayInfo("Username must not be empty.");
            } else if (strcmp(username[i], userInput) == 0)
            {
                displayInfoVar(userInput, "is already taken.");
            } else
            {
                isValid = 1;
            }
            i++;
        } while (i < *numOfAcc && isValid != 1);

    } while (isValid != 1);
    
    // (Password must not be empty)
    isValid = 0;
    do {
        printf("Password: ");
        getStrInput(passInput, 50);
        if (strcmp(passInput, "") != 0)
        {
            isValid = 1;
        } else
        {
            displayInfo("Password must not be empty.");
        }
    } while (isValid != 1);

    // Copy Input to the Array
    strcpy(username[*numOfAcc], userInput);
    strcpy(password[*numOfAcc], passInput);

    *numOfAcc = *numOfAcc + 1;

    displayInfoVar(userInput, "account has been added!");
    
    // Update the file containing the usernames and passwords
    updateAccounts(username, password, *numOfAcc);

}

void updateRecipeBox(recipesType *recipesList, foodItemsType *foodItemsList)
{
    int choice;
    char buffer;
    do {
        displayBreaker();
        printf("[ Update Recipe Box ]\n\n");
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
            AddFoodCalorieInfo(foodItemsList);
            break;

        // View Food-Calorie Chart
        case 2:
            ViewFoodCalorieChart(*foodItemsList);
            break;

        // Save Calorie Info
        case 3:
            SaveCalorieInfo(*foodItemsList);
            break;

        // Load Calorie Info
        case 4:
            LoadCalorieInfo(foodItemsList);
            break;

        // Add Recipe
        case 5:
            AddRecipe(recipesList, *foodItemsList);
            break;

        // Modify Recipe
        case 6:
            ModifyRecipe();
            break;

        // Delete Recipe
        case 7:
            DeleteRecipe();
            break;

        // List Recipe Titles
        case 8:
            ListRecipeTitles();
            break;

        // Scan Recipes
        case 9:
            ScanRecipes(recipesList);
            break;

        // Search Recipe By Title
        case 10:
            SearchRecipeByTitle();
            break;

        // Export Recipes
        case 11:
            ExportRecipes(*recipesList);
            break;

        // Import Recipes
        case 12:
            ImportRecipes(recipesList);
            break;

        // Back
        case 13:
            break;
        
        default:
            displayInfo("Invalid Input");
            break;
        }
    } while (choice != 13);
}

void accessRecipeBox(recipesType *recipesList, foodItemsType *foodItemsList)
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
            displayInfo("Invalid Input");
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

    foodItemsType foodItemsList;
    recipesType recipesList;

    foodItemsList.Count = 0;
    recipesList.Count = 0;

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
                displayInfo("Access Granted!");
                updateRecipeBox(&recipesList, &foodItemsList);
            }   else
            {
                displayInfo("Invalid username or password");
            }      
            break;

        // Access Recipe Box
        case 2:
            accessRecipeBox(&recipesList, &foodItemsList);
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
                    displayInfo("Invalid Input");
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
            displayInfo("Invalid Input");
            break;
        }
    } while (choice != 4);

    return 0;
}