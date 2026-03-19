// #include <stdio.h>
// #include <string.h>
// #include "variables.h"
// #include "display.c"
// #include "file.c"


/*
This function will make the user input the name, unit, quantity and calorie count.
@param foodList A pointer to a struct that contains the array and count of food items
*/
void AddFoodCalorieInfo(foodItemsType *foodList)
{
    int i;
    int unique;
    char string[21];
    float number;

    // Gets the Name
    do {
        i = 0;
        unique = 1;

        printf("Item Name: ");
        getStrInput(string, 20);
        
        // Checks if its empty
        if (strcmp(string, "") == 0) 
        {
            displayInfo("Please input a Name.");
            unique = 0;
        }

        // Loops through all the existing food items
        while (i < foodList->Count && unique == 1)
        {
            // Checks if its a duplicate
            if (strcmp(foodList->ingredient[i].Name, string) == 0)
            {
                displayInfoVar(string, "already exist.");
                unique = 0;
            }
            i++;
        } 
        
    } while (unique != 1);

    // Puts the string into the respective parent struct
    strcpy(foodList->ingredient[foodList->Count].Name, string);
    
    // Gets the quantity
    printf("Quantity: ");
    scanf("%f", &number);
    getchar(); // Gets the '\n'
    foodList->ingredient[foodList->Count].Quantity = number;

    // Gets the unit
    printf("Unit: ");
    getStrInput(string, 15);
    strcpy(foodList->ingredient[foodList->Count].Units, string);

    // Gets the calorie
    printf("Calories: ");
    scanf("%f", &number);
    getchar(); // Gets the '\n'
    foodList->ingredient[foodList->Count].Calories = number;
    
    // Confirms whether the user inputs the correct information
    printf("\n");
    displayBreaker();
    printf("Food Item: %s", foodList->ingredient[foodList->Count].Name);
    printf(" - %.2f %s", foodList->ingredient[foodList->Count].Quantity, foodList->ingredient[foodList->Count].Units);
    printf(" - %.2f Calories\n", foodList->ingredient[foodList->Count].Calories);
    if (displayConfirmation() == 1)
    {
        displayInfo("Food Calorie Info Added");
        // If YES then increment the foodList.Count by 1
        foodList->Count += 1;
    } else
    {
        displayInfo("Adding Food Calorie Info Cancelled");

        // If NO then remove all the inputted info
        strcpy(foodList->ingredient[foodList->Count].Name, "");
        foodList->ingredient[foodList->Count].Quantity = 0;
        strcpy(foodList->ingredient[foodList->Count].Units, "");
        foodList->ingredient[foodList->Count].Calories = 0;
    }
}

/*
This function displays the 10 food items info at a time
@param foodList A struct that contains the array of food items and the count of food items.
*/
void ViewFoodCalorieChart(foodItemsType foodList)
{
    char ch;
    int i;
    int over = 0;
    int multiplier = 0;

    displayBreaker();
    if (foodList.Count != 0)
    {
        // Display 10 food item at a time
        do {
            // Header
            printf("| N# | %-20s | %-10s | %-15s | %-10s |\n", "Food Item", "Quantity", "Units", "Calories");
            // Loops 10 at a time or until the last one
            for (i = 0 + (10 * multiplier); i < 10 + (10 * multiplier) && i < foodList.Count; i++)
            {
                printf("| %-2d | %-20s | %-10.2f | %-15s | %-10.2f |\n", i+1, foodList.ingredient[i].Name, foodList.ingredient[i].Quantity, foodList.ingredient[i].Units, foodList.ingredient[i].Calories);
                if (i+1 >= foodList.Count)
                {
                    over = 1;
                }
            }
            
            // If its not over
            if (over != 1)
            {
                // Request input from the user
                printf("\nType \'N\' to next or Type \'X\' to exit\n"); 
                printf(" > "); 
                scanf("%c", &ch);
                // If user inputs 'N', show the next 10
                if (ch == 'N')
                {
                    multiplier++;
                }
                if (ch != 'N' && ch != 'X')
                {
                    displayInfo("Invalid Input");
                }
            }
        } while (ch != 'X' && over != 1); // Only exits when user inputs 'X'
    } else
    {
        displayInfo("No Existing Food Item To Display");
    }
}

/*
This function saves food items information to whatever file name that the user inputted.
@param foodList A struct that contains the array of food items and the count of food items.
*/
void SaveCalorieInfo(foodItemsType foodList)
{
    int i;
    string20 filename;
    FILE *fileptr;

    // Checks whether there is a food item
    if (foodList.Count != 0)
    {
        /* Gets the filename */
        printf("File name: ");
        do {
            getStrInput(filename, 20);
        } while (strcmp(filename, "") == 0);
    
        if (strcmp(filename, "EXIT") != 0)
        {
            fileptr = fopen(filename, "w");
        
            // Loops until all food items is printed to the file
            for (i = 0; i < foodList.Count; i++)
            {
                fprintf(fileptr, "%s\n", foodList.ingredient[i].Name);
                fprintf(fileptr, "%.2f %s %.1f\n", foodList.ingredient[i].Quantity, foodList.ingredient[i].Units, foodList.ingredient[i].Calories);
    
                fprintf(fileptr, "\n");
            }

            fclose(fileptr);
        }
    } else
    {
        displayInfo("No Existing Food Item");
    }
}

/*
This function loads the food items information to the program from the file the user specify. 
Only loads the information that is unique or not yet added to the program.
@param *foodList A pointer to a struct that contains the array of food items and the count of food items
*/
void LoadCalorieInfo(foodItemsType *foodList)
{
    FILE *fileptr;
    string20 filename;
    
    char ch;
    int i;
    int found = 0;

    string20 strtemp;

    /* Gets the filename */
    printf("File name: ");
    do {
        getStrInput(filename, 20);
    } while (strcmp(filename, "") == 0);

    if (strcmp(filename, "EXIT") != 0)
    {
        fileptr = fopen(filename, "r");
        
        if (fileptr != NULL)
        {
            if (foodList->Count > MAX)
            {
                displayInfo("Food Item List is already at MAX");
            }
            // Checks if its EOF and gets the first character, and also checks whether count is less than MAX (50)
            while (fscanf(fileptr, "%c", &ch) != -1 && foodList->Count < MAX)
            {
                // Get all the information and put them on the last index without changing the count
                getStrInputFile(fileptr, strtemp+1);
                strtemp[0] = ch; // Places the first char that was scanned on the while condition
                
                strcpy(foodList->ingredient[foodList->Count].Name, strtemp);
    
                // Gets Quantity, Units and Calories
                fscanf(fileptr, "%f%c%s%c%f%c%c",     
                    &(foodList->ingredient[foodList->Count].Quantity), &ch,
                    foodList->ingredient[foodList->Count].Units, &ch,
                    &(foodList->ingredient[foodList->Count].Calories), &ch, &ch);
    
                    
                i = 0;
                found = 0;
                while (found != 1 && i < foodList->Count)
                {
                    // Checks whether there is already an entry
                    if (strcmp(foodList->ingredient[i].Name, strtemp) == 0)
                    {
                        found = 1;
    
                        displaySeparator();
    
                        displayInfoVar(strtemp, "already exist.");
    
                        printf("%-10s", "Replace: ");
                        printf("%s - %.2f %s - %.2f Calories\n", foodList->ingredient[i].Name, foodList->ingredient[i].Quantity, foodList->ingredient[i].Units, foodList->ingredient[i].Calories);
                        printf("%-10s", "With: ");
                        printf("%s - %.2f %s - %.2f Calories\n", strtemp, foodList->ingredient[foodList->Count].Quantity, foodList->ingredient[foodList->Count].Units, foodList->ingredient[foodList->Count].Calories);
    
                        displaySeparator();
                        if (displayConfirmation() == 1)
                        {
    
                            strcpy(foodList->ingredient[i].Name, strtemp);
                            foodList->ingredient[i].Quantity = foodList->ingredient[foodList->Count].Quantity;
                            strcpy(foodList->ingredient[i].Units, foodList->ingredient[foodList->Count].Units);
                            foodList->ingredient[i].Calories = foodList->ingredient[foodList->Count].Calories;
                            displayInfoVar(strtemp, "has been replaced.");
                        } else
                        {
                            displayInfoVar(strtemp, "skipped.");
                        }
                        
                    }
                    i++;
                }
    
                // If its unique
                if (found != 1)
                {
                    // Increment Count
                    foodList->Count += 1;
                    displayInfoVar(strtemp, "has been added.");
                }
            }
    
        } else
        {
            displayInfoVar(filename, "does not exist.");    
        }
    
        fclose(fileptr);
    }
}

/*
This function adds ingredients to a recipe that the user specify
@param *recipesList A pointer to a struct that contains the array of recipe and the count of recipes
@param index the index of the recipe in which the ingredients is added
*/
void AddIngredients(recipesType *recipesList, int index)
{
    string20 string;
    int num;

    // Name
    printf("Name of the ingredient: ");
    getStrInput(string, 20);
    strcpy(recipesList->recipes[index].ingredients[recipesList->recipes[index].ingredientsCount].Name, string);
    
    // Quantity
    printf("Quantity: ");
    scanf("%d", &num);
    recipesList->recipes[index].ingredients[recipesList->recipes[index].ingredientsCount].Quantity = num;
    
    // Units
    printf("Units: ");
    getStrInput(string, 15);
    strcpy(recipesList->recipes[index].ingredients[recipesList->recipes[index].ingredientsCount].Units, string);

    recipesList->recipes[index].ingredientsCount += 1;

    displayInfoVar(recipesList->recipes[index].ingredients[recipesList->recipes[index].ingredientsCount].Name, "has been added.");
}

/*
This function deletes an ingredients from a recipe based on the users request
@param *recipesList A pointer to a struct that contains the array of recipe and the count of recipes
@param index the index of the recipe in which the ingredients is being removed
@param num the index of the ingredients being removed in the recipe
*/
void DeleteIngredients(recipesType *recipesList, int index, int num)
{
    int i;

    // Loop until the ingredients being removed is at the end of the array
    for (i = num; i < recipesList->recipes[index].ingredientsCount -1; i++)
    {
        swapIngredient(&(recipesList->recipes[index].ingredients[i]), &(recipesList->recipes[index].ingredients[i+1]));
    }

    // Decrease number 
    recipesList->recipes[index].ingredientsCount -= 1;

    displayInfoVar(recipesList->recipes[index].ingredients[recipesList->recipes[index].ingredientsCount].Name, "has been removed.");
}

/*
This function adds an instruction to a recipe that the user specify
@param *recipesList A pointer to a struct that contains the array of recipe and the count of recipes
@param index the index of the recipe in which the instruction is added
@param num the index in which the instruction is being placed
*/
void AddStep(recipesType *recipesList, int index, int num)
{
    string70 string;
    int i;

    if (recipesList->recipes[index].instructionsCount != 0)
    {
        if (num > recipesList->recipes[index].instructionsCount && num < 0)
        {
            num = recipesList->recipes[index].instructionsCount;
        }
    } else
    {
        num = 0;
    }

    getStrInput(string, 70);
    strcpy(recipesList->recipes[index].instructions[recipesList->recipes[index].instructionsCount], string);

    // if the instruction needs to be at a specific index
    if (num < recipesList->recipes[index].instructionsCount && num > 0)
    {
        // Loop until the last index goes to the specific index
        for (i = recipesList->recipes[index].instructionsCount; i > num; i--)
        {
            swapInstruction(recipesList->recipes[index].instructions[i], recipesList->recipes[index].instructions[i-1]);
        }
    }

    // Increase number 
    recipesList->recipes[index].instructionsCount += 1;

    displayInfo("Instruction has been added.");
}

/*
This function adds an instruction to a recipe that the user specify
@param *recipesList A pointer to a struct that contains the array of recipe and the count of recipes
@param index the index of the recipe in which the instruction is removed
@param num the index in which the instruction is being removed
*/
void DeleteStep(recipesType *recipesList, int index, int num)
{
    int i;

    // Loop until the instructions being removed is at the end of the array
    for (i = num; i < recipesList->recipes[index].instructionsCount -1; i++)
    {
        swapInstruction(recipesList->recipes[index].instructions[i], recipesList->recipes[index].instructions[i+1]);
    }

    // Decrease number 
    recipesList->recipes[index].instructionsCount -= 1;

    displayInfo("Instruction has been removed.");
}

/*
This function...
*/
void ModifyRecipe()
{
    
}

/*
This function creates new recipe based on user's input for name, classification, number of servings, list of ingredients and list
of instruction.
@param *recipesList A pointer to a struct that contains the array of recipe and the count of recipes
@param foodList A struct that contains the array of food items and the count of food items.
*/
void AddRecipe(recipesType *recipesList, foodItemsType foodList)
{
    string20 string;
    int i, unique;
    int num;
    int exit;
    char ch;

    // Loops until the user inputs the dish name without being empty or duplicated from an existing dish
    do {
        i = 0;
        unique = 1;

        printf("Dish Name: ");
        getStrInput(string, 20);
        
        // Checks if its empty
        if (strcmp(string, "") == 0) 
        {
            displayInfo("Please input a Name.");
            unique = 0;
        }

        // Loops through all the existing food items
        while (i < recipesList->Count && unique == 1)
        {
            // Checks if its a duplicate
            if (strcmp(recipesList->recipes[i].dishName, string) == 0)
            {
                displayInfoVar(string, "already exist.");
                unique = 0;
            }
            i++;
        } 
        
    } while (unique != 1);
    strcpy(recipesList->recipes[recipesList->Count].dishName, string);
    
    // Loops until user inputs classification in the correct format
    do {
        unique = 1;
        
        printf("Classification: ");
        getStrInput(string, 15);
        
        // Checks if its empty
        if (strcmp(string, "") == 0 || (strcmp(string, "starter") != 0 && strcmp(string, "main") != 0 && strcmp(string, "dessert") != 0))
        {
            displayInfo("Input either \"starter\", \"main\", or \"dessert\".");
            unique = 0;
        }
    } while (unique != 1);
    strcpy(recipesList->recipes[recipesList->Count].classification, string);

    // Request the user to input the number of servings
    printf("Number of Servings: ");
    scanf("%d", &num);
    recipesList->recipes[recipesList->Count].servingSize = num;

    // Ingredients
    i = 0;
    exit = 0;
    do {

        AddIngredients(recipesList, recipesList->Count);
        i++;

        if (i > 20)
        {
            printf("Ingredients Full");
            exit = 1;
        } else
        {
            printf("Add more ingredients? [Y/N]: ");
            do
            {
                scanf("%c", &ch);
                if (ch == 'N')
                {
                    exit = 1;
                }
            } while (ch != 'Y' && ch != 'N');
            
        }

    } while (i < 20 && exit != 1);  // Loops until user indicates exit (must have at least 1) or ingredients is max

    if (displayConfirmation() == 1)
    {
        displayInfoVar(recipesList->recipes[recipesList->Count].dishName, "has been added.");
        recipesList->Count += 1;
    }

    
}

/*
This function...
*/
void DeleteRecipe()
{

}

/*
This function...
*/
void ListRecipeTitles()
{

}

/*
This function...
*/
void ScanRecipes(recipesType *recipesList)
{
    int i;
    for (i = 0; i < recipesList->Count; i++)
    {
        printf("%s", recipesList->recipes[i].dishName);
    }
}

/*
This function...
*/
void SearchRecipeByTitle()
{

}

/*
This function saves all recipe to the file that the user specify.
@param recipesList A struct that contains the array of recipe and the count of recipes
*/
void ExportRecipes(recipesType recipesList)
{
    int i, j;
    string20 filename;
    FILE *fileptr;

    // Checks whether there is a recipe
    if (recipesList.Count != 0)
    {
        /* Gets the filename */
        printf("File name: ");
        do {
            getStrInput(filename, 20);
        } while (strcmp(filename, "") == 0);
    
        if (strcmp(filename, "EXIT") != 0)
        {
            fileptr = fopen(filename, "w");
        
            // Loops until all recipe is printed to the file
            for (i = 0; i < recipesList.Count; i++)
            {
                fprintf(fileptr, "%s\n", recipesList.recipes[i].dishName);
                fprintf(fileptr, "%d %s\n", recipesList.recipes[i].servingSize, recipesList.recipes[i].classification);
                
                fprintf(fileptr, "Ingredients %d\n", recipesList.recipes[i].ingredientsCount);
                // Loops until all ingredients is printed
                for (j = 0; j < recipesList.recipes[i].ingredientsCount; j++)
                {
                    fprintf(fileptr, "%.2f %s %s\n", recipesList.recipes[i].ingredients[j].Quantity, recipesList.recipes[i].ingredients[j].Units, recipesList.recipes[i].ingredients[j].Name);
                }
                
                fprintf(fileptr, "Steps %d\n", recipesList.recipes[i].instructionsCount);
                // Loops until all instruction (steps) is printed
                for (j = 0; j < recipesList.recipes[i].ingredientsCount; j++)
                {
                    fprintf(fileptr, "%s\n", recipesList.recipes[i].instructions[j]);
                }
                fprintf(fileptr, "\n");
            }
            fclose(fileptr);
        }
    } else
    {
        displayInfo("No Existing Recipe");
    }

}

/*
This function loads recipes from a file to the program.
@param *recipesList A pointer to a struct that contains the array of recipe and the count of recipes.
*/
void ImportRecipes(recipesType *recipesList)
{
    FILE *fileptr;
    string20 filename;
    
    char ch;
    int i, j;
    int found;

    string20 strtemp;

    /* Gets the filename */
    printf("File name: ");
    do {
        getStrInput(filename, 20);
    } while (strcmp(filename, "") == 0);

    if (strcmp(filename, "EXIT") != 0)
    {
        fileptr = fopen(filename, "r");
    
        if (fileptr != NULL)
        {
            if (recipesList->Count > MAX)
            {
                displayInfo("Recipe List is already at MAX");
            }
            while (fscanf(fileptr, "%c", &ch) != -1 && recipesList->Count < MAX)
            {
                // Gets the remaining string of the name
                getStrInputFile(fileptr, strtemp+1);
                strtemp[0] = ch;
                
                strcpy(recipesList->recipes[recipesList->Count].dishName, strtemp);
                
                // Gets the Serving Size, Classification and Ingredients Count
                fscanf(fileptr, "%d%c%s%c%s%c%d%c", 
                    &(recipesList->recipes[recipesList->Count].servingSize), &ch,
                    recipesList->recipes[recipesList->Count].classification, &ch, strtemp, &ch,
                    &(recipesList->recipes[recipesList->Count].ingredientsCount), &ch);
                    
                // Loops to get the ingredients
                for (i = 0; i < recipesList->recipes[recipesList->Count].ingredientsCount; i++)
                {
                    fscanf(fileptr, "%f%c%s%c",
                        &(recipesList->recipes[recipesList->Count].ingredients[i].Quantity), &ch,
                        recipesList->recipes[recipesList->Count].ingredients[i].Units, &ch
                    );
                    
                    getStrInputFile(fileptr, recipesList->recipes[recipesList->Count].ingredients[i].Name);
                }
                
                fscanf(fileptr, "%s%c%d%c",
                    strtemp, &ch,
                    &(recipesList->recipes[recipesList->Count].instructionsCount), &ch
                );
                
                // Loops to get the instruction (steps)
                for (i = 0; i < recipesList->recipes[recipesList->Count].ingredientsCount; i++)
                {
                    getStrInputFile(fileptr, recipesList->recipes[recipesList->Count].instructions[i]);
                }
                
                // Last Next Line
                fscanf(fileptr, "%c", &ch);
                i = 0;
                found = 0;
                while (found != 1 && i < recipesList->Count)
                { 
                    if (strcmp(recipesList->recipes[i].dishName, recipesList->recipes[recipesList->Count].dishName) == 0)
                    {
                        found = 1;

                        displaySeparator();
                        displayInfoVar(recipesList->recipes[recipesList->Count].dishName, "already exist.");
                        
                        /* display the information from the files*/
                        printf("Recipe from file: \n");
                        printf("\t%s - %d people - %s\n",
                            recipesList->recipes[recipesList->Count].dishName,
                            recipesList->recipes[recipesList->Count].servingSize,
                            recipesList->recipes[recipesList->Count].classification
                            );

                        printf("\t%d Ingredients: \n", recipesList->recipes[recipesList->Count].ingredientsCount);
                        for (j = 0; j < recipesList->recipes[recipesList->Count].ingredientsCount; j++)
                        {
                            printf("\t%d. %.2f %s - %s\n", j+1,
                                recipesList->recipes[recipesList->Count].ingredients[j].Quantity,
                                recipesList->recipes[recipesList->Count].ingredients[j].Units,
                                recipesList->recipes[recipesList->Count].ingredients[j].Name
                                );
                        }
                        
                        printf("\t%d Instructions: \n", recipesList->recipes[recipesList->Count].ingredientsCount);
                        for (j = 0; j < recipesList->recipes[recipesList->Count].ingredientsCount; j++)
                        {
                            printf("\t%d. %s\n", j+1,
                                recipesList->recipes[recipesList->Count].instructions[j]
                                );
                        }

                        /* display the information from the program*/
                        printf("Recipe from program: \n");
                        printf("\t%s - %d people - %s\n",
                            recipesList->recipes[i].dishName,
                            recipesList->recipes[i].servingSize,
                            recipesList->recipes[i].classification
                            );

                        printf("\t%d Ingredients: \n", recipesList->recipes[i].ingredientsCount);
                        for (j = 0; j < recipesList->recipes[i].ingredientsCount; j++)
                        {
                            printf("\t%d. %.2f %s - %s\n", j+1,
                                recipesList->recipes[i].ingredients[j].Quantity,
                                recipesList->recipes[i].ingredients[j].Units,
                                recipesList->recipes[i].ingredients[j].Name
                                );
                        }
                        
                        printf("\t%d Instructions: \n", recipesList->recipes[i].ingredientsCount);
                        for (j = 0; j < recipesList->recipes[i].ingredientsCount; j++)
                        {
                            printf("\t%d. %s\n", j+1,
                                recipesList->recipes[i].instructions[j]
                                );
                        }
                        // Confirms whether to replace or not
                        if (displayConfirmation() == 1)
                        {
                            // Name, Serving Size, Classification
                            strcpy(recipesList->recipes[i].dishName, recipesList->recipes[i].dishName);
                            strcpy(recipesList->recipes[i].classification, recipesList->recipes[i].classification);
                            recipesList->recipes[i].servingSize = recipesList->recipes[i].servingSize;

                            // Loop to update ingredients
                            for (j = 0; j < recipesList->recipes[i].ingredientsCount; j++)
                            {
                                strcpy(recipesList->recipes[i].ingredients[j].Name, recipesList->recipes[i].ingredients[j].Name);
                                recipesList->recipes[i].ingredients[j].Quantity = recipesList->recipes[i].ingredients[j].Quantity;
                                strcpy(recipesList->recipes[i].ingredients[j].Units, recipesList->recipes[i].ingredients[j].Units);
                            }

                            // Loop to update instruction
                            for (j = 0; j < recipesList->recipes[i].instructionsCount; j++)
                            {
                                strcpy(recipesList->recipes[i].instructions[j], recipesList->recipes[i].instructions[j]);
                            }

                            displayInfoVar(recipesList->recipes[recipesList->Count].dishName, "has been replaced.");
                        } else
                        {
                            displayInfoVar(recipesList->recipes[recipesList->Count].dishName, "skipped.");
                        }
                    }
                    i++;
                }

                // If its unique, increment count
                if (found != 1)
                {
                    recipesList->Count += 1;
                    displayInfoVar(recipesList->recipes[recipesList->Count].dishName, "has been added.");
                }
            }
        } else
        {
            displayInfoVar(filename, "does not exist.");    
        }
    
        fclose(fileptr);
    }
}

/*
This function...
*/
void GenerateShoppingList()
{

}

/*
This function...
*/
void ScanRecipesByIngredient()
{

}

/*
This function...
*/
void RecommendMenu()
{

}
