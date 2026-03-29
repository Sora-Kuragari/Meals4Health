/*********************************************************************************************************
This is to certify that this project is my own work, based on my personal efforts in studying and applying the concepts learned. I have
constructed the functions and their respective algorithms and corresponding code by myself. The program was run, tested, and
debugged by my own efforts. I further certify that I have not copied in part or whole or otherwise plagiarized the work of other
students and/or persons, nor did I employ the use of AI in any part of the deliverable.
John Hayden R. Acosta, DLSU ID# 12504971
*********************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "variables.h"

#include "helper.c"
#include "functions.c"

/*
This function will make the user input and verify whether the username and password is valid.
@param username[] arrays containing the usernames
@param password[] arrays containing the passwords
@param numOfAcc number of accounts
@return 0 - Invalid, 1 - Valid
*/
int login(string50 username[], string50 password[], int numOfAcc)
{
    int isValid = 0;
    string50 userInput;
    string50 passInput;
    int i;
    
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

/*
This function adding a new account
@param username[] arrays containing the usernames
@param password[] arrays containing the passwords
@param numOfAcc number of accounts
*/
void signup(string50 username[], string50 password[], int *numOfAcc)
{
    string50 userInput;
    string50 passInput;
    int i;
    int isValid;

    
    /* Username and Password Input */
    // (Username must unique and not empty)
    do {
        isValid = 1;

        printf("Username: ");
        getStrInput(userInput, 50);

        if (strcmp(userInput, "") == 0)
        {
            displayInfo("Username must not be empty.");
            isValid = 0;
        }

        i = 0;
        while (i < *numOfAcc && isValid == 1)
        {
            if (strcmp(username[i], userInput) == 0)
            {
                displayInfoVar(userInput, "is already taken.");
                isValid = 0;
            }
            i++;
        } 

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

/*
This function removes an account
@param username[] arrays containing the usernames
@param password[] arrays containing the passwords
@param numOfAcc number of accounts
*/
void deleteAccount(string50 username[], string50 password[], int *numOfAcc)
{
    string50 userInput;
    string50 passInput;
    int i;
    int index = -1;

    
    /* Username and Password Input */
    do {
        printf("Username to be deleted: ");
        getStrInput(userInput, 50);

        if (strcmp(userInput, "") == 0)
        {
            displayInfo("Username must not be empty.");
        }

        for (i = 0; i < *numOfAcc; i++)
        {
            if (strcmp(username[i], userInput) == 0)
            {
                index = i;
            }
        }
    } while (strcmp(userInput, "") == 0);

    if (index != -1)
    {
        printf("Password: ");
        getStrInput(passInput, 50);

        if (strcmp(password[index], passInput) == 0)
        {
            // Put the account at the last index
            for (i = index; i < *numOfAcc-1; i++)
            {
                swapStrings(username[i], username[i+1]);
                swapStrings(password[i], password[i+1]);
            }

            // Decrement
            *numOfAcc = *numOfAcc - 1;

            displayInfo("Account Removed.");
        } else
        {
            displayInfo("Wrong Password");
        }
    } else
    {
        displayInfo("Account did not Exist");
    }

    // Update the file containing the usernames and passwords
    updateAccounts(username, password, *numOfAcc);
}

/*
This function is the main for Update Recipe Box
@param recipesList[] array of recipes
@param foodItemsList[] array of ingredients
@param *foodItemsCount a pointer to the number of recipes inside recipesList
@param *recipesListCount a pointer to the number of ingredients inside foodItemsList
*/
void updateRecipeBox(recipesType recipesList[], foodItemsType foodItemsList[], int *foodItemsCount, int *recipesListCount)
{
    int i;
    int index;
    int choice;
    char buffer;
    string20 name;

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
            AddFoodCalorieInfo(foodItemsList, foodItemsCount);
            break;

        // View Food-Calorie Chart
        case 2:
            ViewFoodCalorieChart(foodItemsList, foodItemsCount);
            break;

        // Save Calorie Info
        case 3:
            SaveCalorieInfo(foodItemsList, foodItemsCount);
            break;

        // Load Calorie Info
        case 4:
            LoadCalorieInfo(foodItemsList, foodItemsCount);
            break;

        // Add Recipe
        case 5:
            AddRecipe(recipesList, recipesListCount);
            break;

        // Modify Recipe
        case 6:
            if (*recipesListCount >= 1)
            {
                ListRecipeTitles(recipesList, recipesListCount);

                printf("Recipe Name: ");
                getStrInput(name, 20);
    
                if (strcmp(name, "") != 0)
                {
                    for (i = 0; i < *recipesListCount; i++)
                    {
                        if (strcmp(name, recipesList[i].dishName) == 0)
                        {
                            index = i;
                        }
                    }
    
                    ModifyRecipe(recipesList, index);
                }
            } else
            {
                displayInfo("No recipe to modify.");
            }

            break;

        // Delete Recipe
        case 7:
            DeleteRecipe(recipesList, recipesListCount);
            break;

        // List Recipe Titles
        case 8:
            ListRecipeTitles(recipesList, recipesListCount);
            break;

        // Scan Recipes
        case 9:
            ScanRecipes(recipesList, foodItemsList, recipesListCount, foodItemsCount);
            break;

        // Search Recipe By Title
        case 10:
            SearchRecipeByTitle(recipesList, foodItemsList, recipesListCount, foodItemsCount);
            break;

        // Export Recipes
        case 11:
            ExportRecipes(recipesList, *recipesListCount);
            break;

        // Import Recipes
        case 12:
            ImportRecipes(recipesList, recipesListCount);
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
/*
This function is the main for Access Recipe Box
@param recipesList[] a pointer to the array of recipes
@param foodItemsList[] a pointer to the array of ingredients
@param *foodItemsCount a pointer to the number of recipes inside recipesList
@param *recipesListCount a pointer to the number of ingredients inside foodItemsList
*/
void accessRecipeBox(recipesType recipesList[], foodItemsType foodItemsList[], int *recipesListCount, int *foodItemsCount)
{
    int choice;
    char ch;

    do {
        displayBreaker();
        printf("[ Access Recipe Box ]\n\n");

        // Choices
        printf("[1] - Load Calorie Info\n");
        printf("[2] - Import Recipes\n");
        printf("[3] - List Recipe Titles\n");
        printf("[4] - Scan Recipes\n");
        printf("[5] - Search Recipe by Title\n");
        printf("[6] - Generate Shopping List\n");
        printf("[7] - Scan Recipes by Ingredient\n");
        printf("[8] - Recommend Menu\n");
        printf("[9] - Return to Main Menu\n"); 

        printf("\n> ");
        scanf("%d", &choice);
        scanf("%c", &ch);

        switch (choice)
        {
        // Load Calorie Info
        case 1:
            LoadCalorieInfo(foodItemsList, foodItemsCount);
            break;
        // Import Recipes
        case 2:
            ImportRecipes(recipesList, recipesListCount);
            break;

        // List Recipe Titles
        case 3:
            ListRecipeTitles(recipesList, recipesListCount);
            break;

        // Scan Recipes
        case 4:
            ScanRecipes(recipesList, foodItemsList, recipesListCount, foodItemsCount);
            break;

        // Search Recipe by Titles
        case 5:
            SearchRecipeByTitle(recipesList, foodItemsList, recipesListCount, foodItemsCount);
            break;
        
        // Generate Shopping List
        case 6:
            GenerateShoppingList(recipesList, recipesListCount);
            break;

        // Scan Recipes by Ingredient
        case 7:
            ScanRecipesByIngredient(recipesList, foodItemsList, recipesListCount, foodItemsCount);
            break;

        // Recommend Menu
        case 8:
            RecommendMenu(recipesList, foodItemsList, recipesListCount, foodItemsCount);
            break;

        // Back to Main Menu
        case 9:
            break;
        
        default:
            displayInfo("Invalid Input");
            break;
        }
    } while (choice != 9);
}

/*
This function is the starting point of the program
*/
int main()
{
    // Variables
    int choice;
    char ch;
    int numOfAcc;
    string50 username[20];
    string50 password[20];

    foodItemsType foodItemsList[50];
    recipesType recipesList[50];

    int foodItemsCount = 0;
    int recipesCount = 0;

    srand(time(0)); // Set seed

    // Get the number of account and read the "accounts.txt" for other accounts
    numOfAcc = getAccounts(username, password);

    do {
        displayBreaker();
        printf("[ MAIN MENU ]\n\n");

        printf("[1] - Update Recipe Box\n");
        printf("[2] - Access Recipe Box\n");
        printf("[3] - Settings\n");
        printf("[4] - Exit\n");

        printf("\n> ");
        scanf("%d", &choice);
        scanf("%c", &ch);
        switch (choice)
        {
        // Update Recipe Box
        case 1:      
            // Requires the user to login
            if (login(username, password, numOfAcc))
            {
                displayInfo("Access Granted!");
                updateRecipeBox(recipesList, foodItemsList, &foodItemsCount, &recipesCount);
            }   else
            {
                displayInfo("Invalid username or password");
            }

            // Remove all info
            foodItemsCount = 0;
            recipesCount = 0;
            break;

        // Access Recipe Box
        case 2:
            accessRecipeBox(recipesList, foodItemsList, &recipesCount, &foodItemsCount);

            // Remove all info
            foodItemsCount = 0;
            recipesCount = 0;
            break;

        // Accounts
        case 3:
            // signup(username, password, &numOfAcc);

            /* Feature? */
            do {
                numOfAcc = getAccounts(username, password);

                displayBreaker();                
                printf("[1] - Add Account\n");
                printf("[2] - Remove Account\n");
                printf("[3] - Back\n");
                printf("\n> ");

                scanf("%d", &choice);
                scanf("%c", &ch);
                switch (choice)
                {
                // Add Account
                case 1:
                    signup(username, password, &numOfAcc);
                    break;

                // Remove Account
                case 2:
                    deleteAccount(username, password, &numOfAcc);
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