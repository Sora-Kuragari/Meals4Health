/*
This function will make the user input the name, unit, quantity and calorie count.
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void AddFoodCalorieInfo(foodItemsType foodList[], int *foodListCount)
{
    int i;
    int unique;
    char string[21];
    float number;

    displayBreaker();

    if (*foodListCount != 50)
    {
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
            while (i < *foodListCount && unique == 1)
            {
                // Checks if its a duplicate
                if (strcmp(foodList[i].Name, string) == 0)
                {
                    displayInfoVar(string, "already exist.");
                    unique = 0;
                }
                i++;
            } 
            
        } while (unique != 1);
    
        // Puts the string into the respective parent struct
        strcpy(foodList[*foodListCount].Name, string);
        
        // Gets the quantity
        printf("Quantity: ");
        scanf("%f", &number);
        getchar(); // Gets the '\n'
        foodList[*foodListCount].Quantity = number;
    
        // Gets the unit
        printf("Unit: ");
        getStrInput(string, 15);
        strcpy(foodList[*foodListCount].Units, string);
    
        // Gets the calorie
        printf("Calories: ");
        scanf("%f", &number);
        getchar(); // Gets the '\n'
        foodList[*foodListCount].Calories = number;
        
        // Confirms whether the user inputs the correct information
        printf("\n");
        displaySeparator();
        printf("Food Item: %s", foodList[*foodListCount].Name);
        printf(" - %.2f %s", foodList[*foodListCount].Quantity, foodList[*foodListCount].Units);
        printf(" - %.2f Calories\n", foodList[*foodListCount].Calories);
        if (displayConfirmation() == 1)
        {
            displayInfo("Food Calorie Info Added");
            // If YES then increment the foodList.Count by 1
            *foodListCount = *foodListCount + 1;
        } else
        {
            displayInfo("Adding Food Calorie Info Cancelled");
        }
    } else
    {
        displayInfo("Food List is already full.");
    }
}

/*
This function displays the 10 food items info at a time
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void ViewFoodCalorieChart(foodItemsType foodList[], int *foodListCount)
{
    char ch;
    int i;
    int over = 0;
    int multiplier = 0;

    displayBreaker();
    if (*foodListCount != 0)
    {
        // Display 10 food item at a time
        do {
            // Header
            printf("| N# | %-20s | %-10s | %-15s | %-10s |\n", "Food Item", "Quantity", "Units", "Calories");
            // Loops 10 at a time or until the last one
            for (i = 0 + (10 * multiplier); i < 10 + (10 * multiplier) && i < *foodListCount; i++)
            {
                printf("| %-2d | %-20s | %-10.2f | %-15s | %-10.2f |\n", i+1, foodList[i].Name, foodList[i].Quantity, foodList[i].Units, foodList[i].Calories);
                if (i+1 >= *foodListCount)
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
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void SaveCalorieInfo(foodItemsType foodList[], int *foodListCount)
{
    int i;
    string20 filename;
    FILE *fileptr;

    displayBreaker();

    // Checks whether there is a food item
    if (*foodListCount != 0)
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
            for (i = 0; i < *foodListCount; i++)
            {
                fprintf(fileptr, "%s\n", foodList[i].Name);
                fprintf(fileptr, "%.2f %s %.1f\n", foodList[i].Quantity, foodList[i].Units, foodList[i].Calories);
    
                fprintf(fileptr, "\n");
            }

            displayInfo("Food Item Info Saved.");
            fclose(fileptr);
        }
    } else
    {
        displayInfo("No Existing Food Item");
    }
}

/*
This function loads the food items information to the program from the file the user specify. 
Only loads the information that is unique or not yet added to the program and stops if MAX is reached.
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void LoadCalorieInfo(foodItemsType foodList[], int *foodListCount)
{
    FILE *fileptr;
    string20 filename;
    
    char ch;
    int i;
    int found = 0;

    string20 strtemp;

    displayBreaker();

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
            if (*foodListCount > MAX)
            {
                displayInfo("Food Item List is already at MAX");
            }
            // Checks if its EOF and gets the first character, and also checks whether count is less than MAX (50)
            while (fscanf(fileptr, "%c", &ch) != -1 && *foodListCount < MAX)
            {
                // Get all the information and put them on the last index without changing the count
                getStrInputFile(fileptr, strtemp+1);
                strtemp[0] = ch; // Places the first char that was scanned on the while condition
                
                strcpy(foodList[*foodListCount].Name, strtemp);
    
                // Gets Quantity, Units and Calories
                fscanf(fileptr, "%f%c%s%c%f%c%c",     
                    &(foodList[*foodListCount].Quantity), &ch,
                    foodList[*foodListCount].Units, &ch,
                    &(foodList[*foodListCount].Calories), &ch, &ch
                );
                    
                i = 0;
                found = 0;
                while (found != 1 && i < *foodListCount)
                {
                    // Checks whether there is already an entry
                    if (strcmp(foodList[i].Name, strtemp) == 0)
                    {
                        found = 1;
    
                        displaySeparator();
    
                        displayInfoVar(strtemp, "already exist.");
    
                        printf("%-10s", "Replace: ");
                        printf("%s - %.2f %s - %.2f Calories\n", foodList[i].Name, foodList[i].Quantity, foodList[i].Units, foodList[i].Calories);
                        printf("%-10s", "With: ");
                        printf("%s - %.2f %s - %.2f Calories\n", strtemp, foodList[*foodListCount].Quantity, foodList[*foodListCount].Units, foodList[*foodListCount].Calories);
    
                        displaySeparator();
                        if (displayConfirmation() == 1)
                        {
                            strcpy(foodList[i].Name, strtemp);
                            foodList[i].Quantity = foodList[*foodListCount].Quantity;
                            strcpy(foodList[i].Units, foodList[*foodListCount].Units);
                            foodList[i].Calories = foodList[*foodListCount].Calories;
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
                    *foodListCount = *foodListCount + 1;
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
@param recipesList[] Array of recipes that contains information
@param index the index of the recipe in which the ingredients is added
*/
void AddIngredients(recipesType recipesList[], int index)
{
    string20 string;
    int num;
    char ch;

    displaySeparator();

    printf("Ingredient %d\n", recipesList[index].ingredientsCount+1);

    // Name
    do {
        printf("Name: ");
        getStrInput(string, 20);
        if (strcmp(string, "") == 0)
        {
            displayInfo("Name cannot be empty.");
        }
    } while (strcmp(string, "") == 0);
    strcpy(recipesList[index].ingredients[recipesList[index].ingredientsCount].Name, string);
    
    // Quantity
    printf("Quantity: ");
    scanf("%d", &num);
    scanf("%c", &ch);   // buffer
    recipesList[index].ingredients[recipesList[index].ingredientsCount].Quantity = num;
    
    // Units
    printf("Units: ");
    do {
        getStrInput(string, 15);
        if (strcmp(string, "") == 0)
        {
            displayInfo("Enter units.");
        }
    } while (strcmp(string, "") == 0);
    strcpy(recipesList[index].ingredients[recipesList[index].ingredientsCount].Units, string);

    displayInfoVar(recipesList[index].ingredients[recipesList[index].ingredientsCount].Name, "has been added.");
    
    recipesList[index].ingredientsCount += 1;
}

/*
This function deletes an ingredients from a recipe based on the users request
@param recipesList[] Array of recipes that contains information
@param index the index of the recipe in which the ingredients is being removed
@param num the index of the ingredients being removed in the recipe
*/
void DeleteIngredients(recipesType recipesList[], int index, int num)
{
    int i;

    // Check if there is more than one
    if (recipesList[index].ingredientsCount != 1)
    {
        // check if the num being deleted is in range
        if (num <= recipesList[index].ingredientsCount && num >= 0)
        {
            // Loop until the ingredients being removed is at the end of the array
            for (i = num-1; i < recipesList[index].ingredientsCount; i++)
            {
                swapIngredient(&(recipesList[index].ingredients[i]), &(recipesList[index].ingredients[i+1]));
            }
        
            // Decrease number 
            recipesList[index].ingredientsCount -= 1;
        
            displayInfoVar(recipesList[index].ingredients[recipesList[index].ingredientsCount].Name, "has been removed.");
        } else
        {
            displayInfo("Input is invalid");
        }
    } else
    {
        displayInfo("Cannot delete ingredient any further.");
    }
}

/*
This function adds an instruction to a recipe that the user specify
@param recipesList[] Array of recipes that contains information
@param index the index of the recipe in which the instruction is added
@param num the index in which the instruction is being placed
*/
void AddStep(recipesType recipesList[], int index, int num)
{
    string70 string;
    int i;

    displaySeparator();

    if (recipesList[index].instructionsCount != 0)
    {
        // Check to not overthrow
        if (num > recipesList[index].instructionsCount && num < 0)
        {
            num = recipesList[index].instructionsCount;
        }
    } else
    {
        num = 1;
    }

    // Get the input
    printf("Step %d: ", num);
    do {
        getStrInput(string, 70);
        if (strcmp(string, "") == 0)
        {
            displayInfo("Enter a name.");
        }
    } while (strcmp(string, "") == 0);
    strcpy(recipesList[index].instructions[recipesList[index].instructionsCount], string);

    // if the instruction needs to be at a specific index
    if (num <= recipesList[index].instructionsCount && num > 0)
    {
        // Loop until the last index goes to the specific index
        for (i = recipesList[index].instructionsCount; i > num - 1; i--)
        {
            swapInstruction(recipesList[index].instructions[i], recipesList[index].instructions[i-1]);
        }
    }

        // Increase number 
    recipesList[index].instructionsCount += 1;

    displayInfo("Instruction has been added.");
}

/*
This function adds an instruction to a recipe that the user specify
@param recipesList[] Array of recipes that contains information
@param index the index of the recipe in which the instruction is removed
@param num the index in which the instruction is being removed
*/
void DeleteStep(recipesType recipesList[], int index, int num)
{
    int i;

    if (recipesList[index].instructionsCount != 1)
    {
        // Loop until the instructions being removed is at the end of the array
        for (i = num-1; i < recipesList[index].instructionsCount; i++)
        {
            swapInstruction(recipesList[index].instructions[i], recipesList[index].instructions[i+1]);
        }
    
        // Decrease number 
        recipesList[index].instructionsCount -= 1;
    
        displayInfo("Instruction has been removed.");
    } else
    {
        displayInfo("Cannot delete instructions any further.");
    }
}

/*
This function serves as a menu when modifying a recipe and calls the appropriate function.
@param recipesList[] Array of recipes that contains information
@param index the index of the recipe in which is being modified
*/
void ModifyRecipe(recipesType recipesList[], int index)
{
    int i;
    int choice, num;
    char buffer;

    do {
        displayBreaker();
        printf("[%s]\n", recipesList[index].dishName);
        printf("[1] - Add Ingredients\n");
        printf("[2] - Remove Ingredients\n");
        printf("[3] - Add Instruction\n");
        printf("[4] - Remove Instruction\n");
        printf("[5] - Return\n");

        printf("\n> ");
        scanf("%d", &choice);
        scanf("%c", &buffer);

        switch (choice)
        {
        case 1:
            if (recipesList[index].ingredientsCount < 20)
            {
                AddIngredients(recipesList, index);
            } else
            {
                displayInfo("Ingredients is already full");
            }
            break;
        case 2:
            printf("Ingredients\n");
            for (i = 0; i < recipesList[index].ingredientsCount; i++)
            {
                printf("%d. %.2f %s of %s\n", i+1,
                    recipesList[index].ingredients[i].Quantity,
                    recipesList[index].ingredients[i].Units,
                    recipesList[index].ingredients[i].Name
                    );
            }

            printf("Number where to remove: ");
            scanf("%d", &num);
            scanf("%c", &buffer);

            DeleteIngredients(recipesList, index, num);
            break;
        case 3:
        case 4:
            printf("Instructions\n");
            for (i = 0; i < recipesList[index].instructionsCount; i++)
            {
                printf("%d. %s\n", i+1, recipesList[index].instructions[i]);
            }

            if (choice == 3)
            {
                if (recipesList[index].instructionsCount < 15)
                {
                    printf("Number where to insert: ");
                    scanf("%d", &num);
                    scanf("%c", &buffer);
                    AddStep(recipesList, index, num);
                } else
                {
                    displayInfo("Instructions is already full.");
                }
            } else if (choice == 4)
            {
                printf("Number where to remove: ");
                scanf("%d", &num);
                scanf("%c", &buffer);
                DeleteStep(recipesList, index, num);
            }
            break;

        case 5:
            break;
        
        default:
            displayInfo("Invalid Input");
            break;
        }

    } while (choice != 5);

}

/*
This function creates new recipe based on user's input for name, classification, number of servings,
list of ingredients and list of instruction.
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
*/
void AddRecipe(recipesType recipesList[], int *recipesListCount)
{
    string20 string;
    int i, unique;
    int num;
    int exit;
    char ch, buffer;

    if (*recipesListCount != 50)
    {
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
            while (i < *recipesListCount && unique == 1)
            {
                // Checks if its a duplicate
                if (strcmp(recipesList[i].dishName, string) == 0)
                {
                    displayInfoVar(string, "already exist.");
                    unique = 0;
                }
                i++;
            } 
            
        } while (unique != 1);
        strcpy(recipesList[*recipesListCount].dishName, string);
        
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
        strcpy(recipesList[*recipesListCount].classification, string);
    
        // Request the user to input the number of servings
        printf("Number of Servings: ");
        scanf("%d", &num);
        scanf("%c", &buffer);   // buffer
        recipesList[*recipesListCount].servingSize = num;
    
        recipesList[*recipesListCount].ingredientsCount = 0;
        recipesList[*recipesListCount].instructionsCount = 0;
    
        // Ingredients
        i = 0;
        exit = 0;
    
        do {
            AddIngredients(recipesList, *recipesListCount);
            i++;
    
            // If full
            if (i >= 20)
            {
                printf("Ingredients Full");
                exit = 1;
            } else
            {
                // Ask if it needs more
                printf("Add more ingredients? [Y/N]: ");
                do
                {
                    scanf("%c", &ch);
                    scanf("%c", &buffer);   // buffer
                    if (ch == 'N')
                    {
                        exit = 1;
                    }
                } while (ch != 'Y' && ch != 'N');
            }
    
        } while (i < 20 && exit != 1);  // Loops until user indicates exit (must have at least 1) or ingredients is max
        
        // Instruction
        i = 0;
        exit = 0;
        do {
            AddStep(recipesList, *recipesListCount, i+1);
            i++;
    
            if (i >= 15)
            {
                printf("Instructions Full");
                exit = 1;
            } else
            {
                // Ask if it needs more
                printf("Add more instructions? [Y/N]: ");
                do
                {
                    scanf("%c", &ch);
                    scanf("%c", &buffer);   // buffer
                    if (ch == 'N')
                    {
                        exit = 1;
                    }
                } while (ch != 'Y' && ch != 'N');
            }
    
        } while (i < 20 && exit != 1);  // Loops until user indicates exit (must have at least 1) or instructions is max
        
        // Confirms
        printf("Add %s?\n", recipesList[*recipesListCount].dishName);
        if (displayConfirmation() == 1)
        {
            displayInfoVar(recipesList[*recipesListCount].dishName, "has been added.");
            *recipesListCount = *recipesListCount + 1;
        }
    } else
    {
        displayInfo("Recipes List is Already Full.");
    }
    
}

/*
This function displays all recipe stored alphabetical order based on Ascii value
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
*/
void ListRecipeTitles(recipesType recipesList[], int *recipesListCount)
{
    int i;

    if (*recipesListCount != 0)
    {
        displayBreaker();
        printf("Recipes:\n");

        // Sort
        sortRecipes(recipesList, *recipesListCount);

        // display
        for (i = 0; i < *recipesListCount; i++)
        {
            printf("~ %s\n", recipesList[i].dishName);
        }
    } else
    {
        displayInfo("No Existing Recipe to display.");
    }
}

/*
This function deletes the entire recipe information inputted by the user
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
*/
void DeleteRecipe(recipesType recipesList[], int *recipesListCount)
{
    int i, num = -1;
    int exit = 0;
    int status = 0;
    string20 name;

    if (*recipesListCount != 0)
    {
        ListRecipeTitles(recipesList, recipesListCount);

        do {
            do {
                printf("Enter the recipe name: ");
                getStrInput(name, 20);
                
                if (strcmp(name, "") == 0)
                {
                    displayInfo("Name cannot be blank");
                }

            } while (strcmp(name, "") == 0);

            i=0;
            while(i < *recipesListCount && num == -1)
            {
                if (strcmp(name, recipesList[i].dishName) == 0)
                {
                    num = i;
                    exit = 1;
                    status = 0;
                } else
                {
                    exit = 1;
                    status = 1;
                }
                i++;
            } 
            
        } while (exit != 1);
        
        if (status != 1)
        {
            // Loop until the instructions being removed is at the end of the array
            for (i = num; i < *recipesListCount -1; i++)
            {
                swapRecipe(&(recipesList[i]), &(recipesList[i+1]));
            }
        
            // Decrease number 
            *recipesListCount = *recipesListCount - 1;
        
            displayInfoVar(name, "has been removed.");
        } else
        {
            displayInfoVar(name, "does not exist.");
        }

    } else
    {
        displayInfo("No existing recipe to be deleted");
    }

}

/*
This function displays all the information about one recipe at a time
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void ScanRecipes(recipesType recipesList[], foodItemsType foodList[], int *recipesListCount, int *foodListCount)
{
    char ch, buffer;
    int i;
    int exit = 0;

    displayBreaker();
    if (*recipesListCount != 0)
    {
        // Sort
        sortRecipes(recipesList, *recipesListCount);

        // Display all information of one recipe at a time
        i = 0;
        do {
            printf("[Showing %d out of %d]\n", i+1, *recipesListCount);
            // Display
            displayRecipe(recipesList, foodList, *foodListCount, i);

            // Request input from the user
            printf("\nType \'N\' to next, \'P\' to previous or \'X\' to exit: "); 
            do
            {
                scanf("%c", &ch);
                scanf("%c", &buffer);

                if (ch == 'X')
                {
                    exit = 1;
                }
            } while (ch != 'N' && ch != 'X' && ch != 'P');

            if (ch == 'P')
            {
                i--;
                displaySeparator();
            } else if (ch == 'N')
            {
                i++;
                displaySeparator();
            }
        } while (exit != 1 && i < *recipesListCount && i >= 0); // Only exits when user inputs 'X' or its already end
    } else
    {
        displayInfo("No Existing Recipes To Display");
    }
}

/*
This function display the information of a recipe that the user requested
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void SearchRecipeByTitle(recipesType recipesList[], foodItemsType foodList[], int *recipesListCount, int *foodListCount)
{
    string20 name;
    int i;
    int found = 0;

    displayBreaker();
    if (*recipesListCount != 0)
    {
        ListRecipeTitles(recipesList, recipesListCount);

        printf("Recipe Name: ");
        do {
            getStrInput(name, 20);
        } while (strcmp(name, "") == 0);

        i = 0;
        do {
            if (strcmp(name, recipesList[i].dishName) == 0)
            {
                found = 1;
            } else
            {
                i++;
            }
        } while (i < *recipesListCount && found != 1);

        // If it matches
        if (found == 1)
        {
            displaySeparator();
            displayRecipe(recipesList, foodList, *foodListCount, i);
        } else
        {
            displayInfoVar(name, "does not exist.");
        }
        
    } else
    {
        displayInfo("No Existing Recipe To Display.");
    }
}

/*
This function saves all recipe to the file that the user specify.
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
*/
void ExportRecipes(recipesType recipesList[], int recipesListCount)
{
    int i, j;
    string20 filename;
    FILE *fileptr;

    displayBreaker();
    // Checks whether there is a recipe
    if (recipesListCount != 0)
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
            for (i = 0; i < recipesListCount; i++)
            {
                fprintf(fileptr, "%s\n", recipesList[i].dishName);
                fprintf(fileptr, "%d %s\n", recipesList[i].servingSize, recipesList[i].classification);
                
                fprintf(fileptr, "Ingredients %d\n", recipesList[i].ingredientsCount);
                // Loops until all ingredients is printed
                for (j = 0; j < recipesList[i].ingredientsCount; j++)
                {
                    fprintf(fileptr, "%.2f %s %s\n", recipesList[i].ingredients[j].Quantity, recipesList[i].ingredients[j].Units, recipesList[i].ingredients[j].Name);
                }
                
                fprintf(fileptr, "Steps %d\n", recipesList[i].instructionsCount);
                // Loops until all instruction (steps) is printed
                for (j = 0; j < recipesList[i].instructionsCount; j++)
                {
                    fprintf(fileptr, "%s\n", recipesList[i].instructions[j]);
                }
                fprintf(fileptr, "\n");
            }
            fclose(fileptr);
        }

        displayInfo("Recipes Saved.");

    } else
    {
        displayInfo("No Existing Recipe");
    }

}

/*
This function loads recipes from a file to the program.
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
*/
void ImportRecipes(recipesType recipesList[], int *recipesListCount)
{
    FILE *fileptr;
    string20 filename;
    
    char ch;
    int i, j;
    int found;

    string20 strtemp;

    displayBreaker();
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
            if (*recipesListCount >= MAX)
            {
                displayInfo("Recipe List is already at MAX");
            }
            while (fscanf(fileptr, "%c", &ch) != -1 && *recipesListCount < MAX)
            {
                // Gets the remaining string of the name
                getStrInputFile(fileptr, strtemp+1);
                strtemp[0] = ch;
                
                strcpy(recipesList[*recipesListCount].dishName, strtemp);
                
                // Gets the Serving Size, Classification and Ingredients Count
                fscanf(fileptr, "%d%c%s%c%s%c%d%c", 
                    &(recipesList[*recipesListCount].servingSize), &ch,
                    recipesList[*recipesListCount].classification, &ch, strtemp, &ch,
                    &(recipesList[*recipesListCount].ingredientsCount), &ch);
                    
                // Loops to get the ingredients
                for (i = 0; i < recipesList[*recipesListCount].ingredientsCount; i++)
                {
                    fscanf(fileptr, "%f%c%s%c",
                        &(recipesList[*recipesListCount].ingredients[i].Quantity), &ch,
                        recipesList[*recipesListCount].ingredients[i].Units, &ch
                    );
                    
                    getStrInputFile(fileptr, recipesList[*recipesListCount].ingredients[i].Name);
                }
                
                fscanf(fileptr, "%s%c%d%c",
                    strtemp, &ch,
                    &(recipesList[*recipesListCount].instructionsCount), &ch
                );
                
                // Loops to get the instruction (steps)
                for (i = 0; i < recipesList[*recipesListCount].instructionsCount; i++)
                {
                    getStrInputFile(fileptr, recipesList[*recipesListCount].instructions[i]);
                }
                
                // Last Next Line
                fscanf(fileptr, "%c", &ch);
                i = 0;
                found = 0;
                while (found != 1 && i < *recipesListCount)
                { 
                    if (strcmp(recipesList[i].dishName, recipesList[*recipesListCount].dishName) == 0)
                    {
                        found = 1;

                        displaySeparator();
                        displayInfoVar(recipesList[*recipesListCount].dishName, "already exist.");
                        
                        /* display the information from the files*/
                        printf("Recipe from file: \n");
                        printf("\t%s - %d people - %s\n",
                            recipesList[*recipesListCount].dishName,
                            recipesList[*recipesListCount].servingSize,
                            recipesList[*recipesListCount].classification
                            );

                        printf("\t%d Ingredients: \n", recipesList[*recipesListCount].ingredientsCount);
                        for (j = 0; j < recipesList[*recipesListCount].ingredientsCount; j++)
                        {
                            printf("\t%d. %.2f %s - %s\n", j+1,
                                recipesList[*recipesListCount].ingredients[j].Quantity,
                                recipesList[*recipesListCount].ingredients[j].Units,
                                recipesList[*recipesListCount].ingredients[j].Name
                                );
                        }
                        
                        printf("\t%d Instructions: \n", recipesList[*recipesListCount].ingredientsCount);
                        for (j = 0; j < recipesList[*recipesListCount].ingredientsCount; j++)
                        {
                            printf("\t%d. %s\n", j+1,
                                recipesList[*recipesListCount].instructions[j]
                                );
                        }

                        /* display the information from the program*/
                        printf("Recipe from program: \n");
                        printf("\t%s - %d people - %s\n",
                            recipesList[i].dishName,
                            recipesList[i].servingSize,
                            recipesList[i].classification
                            );

                        printf("\t%d Ingredients: \n", recipesList[i].ingredientsCount);
                        for (j = 0; j < recipesList[i].ingredientsCount; j++)
                        {
                            printf("\t%d. %.2f %s - %s\n", j+1,
                                recipesList[i].ingredients[j].Quantity,
                                recipesList[i].ingredients[j].Units,
                                recipesList[i].ingredients[j].Name
                                );
                        }
                        
                        printf("\t%d Instructions: \n", recipesList[i].ingredientsCount);
                        for (j = 0; j < recipesList[i].ingredientsCount; j++)
                        {
                            printf("\t%d. %s\n", j+1,
                                recipesList[i].instructions[j]
                                );
                        }
                        // Confirms whether to replace or not
                        if (displayConfirmation() == 1)
                        {
                            // Name, Serving Size, Classification
                            strcpy(recipesList[i].dishName, recipesList[*recipesListCount].dishName);
                            strcpy(recipesList[i].classification, recipesList[*recipesListCount].classification);
                            recipesList[i].servingSize = recipesList[*recipesListCount].servingSize;

                            // Loop to update ingredients
                            for (j = 0; j < recipesList[i].ingredientsCount; j++)
                            {
                                strcpy(recipesList[i].ingredients[j].Name, recipesList[*recipesListCount].ingredients[j].Name);
                                recipesList[i].ingredients[j].Quantity = recipesList[*recipesListCount].ingredients[j].Quantity;
                                strcpy(recipesList[i].ingredients[j].Units, recipesList[*recipesListCount].ingredients[j].Units);
                            }

                            // Loop to update instruction
                            for (j = 0; j < recipesList[i].instructionsCount; j++)
                            {
                                strcpy(recipesList[i].instructions[j], recipesList[*recipesListCount].instructions[j]);
                            }

                            displayInfoVar(recipesList[*recipesListCount].dishName, "has been replaced.");
                        } else
                        {
                            displayInfoVar(recipesList[*recipesListCount].dishName, "skipped.");
                        }
                    }
                    i++;
                }

                // If its unique, increment count
                if (found != 1)
                {
                    displayInfoVar(recipesList[*recipesListCount].dishName, "has been added.");
                    *recipesListCount += 1;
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
This function generates a shopping list based on the recipe the user picked
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
*/
void GenerateShoppingList(recipesType recipesList[], int *recipesListCount)
{
    string20 name;
    int i, j;
    int found = 0;
    int index;
    int multi = 0;

    displayBreaker();

    // Check if there is an existing recipe
    if (*recipesListCount != 0)
    {
        // Display all the recipe title
        ListRecipeTitles(recipesList, recipesListCount);
    
        // Get input
        do {
            printf("Enter name: ");
            getStrInput(name, 20);

            if (strcmp(name, "") == 0)
            {
                displayInfo("Name cannot be empty.");
            }
        } while (strcmp(name, "") == 0);

        for (i = 0; i < *recipesListCount; i++)
        {
            if (strcmp(name, recipesList[i].dishName) == 0)
            {
                found = 1;
                index = i;
            }
        }

        // If found then generate
        if (found == 1)
        {
            printf("For how many people?: ");
            scanf("%d", &multi);

            printf("[Shopping List]\n");
            for (j = 0; j < recipesList[index].ingredientsCount; j++)
            {
                printf("%d. %.2f %s %s\n", j+1,
                    (recipesList[index].ingredients[j].Quantity / recipesList[index].servingSize) * multi,
                    recipesList[index].ingredients[j].Units,
                    recipesList[index].ingredients[j].Name
                );
            }
        } else
        {
            displayInfoVar(name, "is not found.");
        }

    } else
    {
        displayInfo("No Existing Recipe To Generate From.");
    }

}

/*
This function display the information of a recipe based on a ingredients used that the user requested
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void ScanRecipesByIngredient(recipesType recipesList[], foodItemsType foodList[], int *recipesListCount, int *foodListCount)
{
    string20 name;
    int i, j;
    int found[MAX];
    int index = 0;
    char ch, buffer;
    int exit;

    displayBreaker();
    if (*recipesListCount != 0)
    {
        // Sort
        sortRecipes(recipesList, *recipesListCount);

        // Gets the ingredient name
        do {
            printf("Ingredient Name: ");
            getStrInput(name, 20);

            if (strcmp(name, "") == 0)
            {
                displayInfo("Cannot be empty");
            }
        } while (strcmp(name, "") == 0);

        // loops through all the recipe
        for (i = 0; i < *recipesListCount; i++)
        {
            // loops through all ingredients inside a recipe
            for (j = 0; j < recipesList[i].ingredientsCount; j++)
            {
                if (strcmp(name, recipesList[i].ingredients[j].Name) == 0)
                {
                    found[index] = i; // Get the index;
                    index++;
                }
            }
        }

        // If at least one matches
        if (index != 0)
        {
            // Display all information of one recipe at a time
            i = 0;
            do {
                printf("[Showing %d out of %d]\n", i+1, index);
                // Display
                displayRecipe(recipesList, foodList, *foodListCount, found[i]);

                // Request input from the user
                printf("\nType \'N\' to next, \'P\' to previous or \'X\' to exit: "); 
                do
                {
                    scanf("%c", &ch);
                    scanf("%c", &buffer);

                    if (ch == 'X')
                    {
                        exit = 1;
                    }
                } while (ch != 'N' && ch != 'X' && ch != 'P');

                if (ch == 'P')
                {
                    i--;
                    displaySeparator();
                } else if (ch == 'N')
                {
                    i++;
                    displaySeparator();
                }
            } while (exit != 1 && i < index && i >= 0); // Only exits when user inputs 'X' or its already end
        } else
        {
            displayInfo("No recipe has that ingredient.");
        }
        
    } else
    {
        displayInfo("No Existing Recipe To Display.");
    }
}

/*
This function recommends a meal (main, main and starter, or main, starter and dessert)
based on users inputted target calorie intake
@param recipesList[] Array of recipes that contains information
@param *recipesListCount The number of recipes inside recipesList[]
@param foodList[] Array of ingredients that contains information
@param *foodListCount The number of ingredients inside foodList[]
*/
void RecommendMenu(recipesType recipesList[], foodItemsType foodList[], int *recipesListCount, int *foodListCount)
{
    int i;
    char ch;
    float totalCalorie = 0;
    float calorie = 0;

    int indexVal[*recipesListCount];
    int index;
    int tries = 0;
    int found = 0;

    int pickedIndex[3] = {-1, -1, -1}; // 0=main,1=starter,2=dessert
    int picking = 0;
    int order[3] = {1, 0, 2}; // starter, main, dessert


    if (*recipesListCount != 0)
    {
        displayBreaker();
        printf("Target Calorie Intake: ");
        scanf("%f", &totalCalorie);
        scanf("%c", &ch);
    
        // initialize
        for (i = 0; i < *recipesListCount; i++)
        {
            indexVal[i] = 0;
        }
    
        do {
            // Check if its already tried
            do {
                index = randomValue(0, *recipesListCount - 1);
            } while (indexVal[index] != 0);
    
            indexVal[index] = 1;
            tries++;
    
            // Check classification
            switch (picking)
            {
                case 0:
                    if (strcmp(recipesList[index].classification, "main") == 0)
                    {
                        calorie = calculateCalories(recipesList, foodList, *foodListCount, index);
    
                        // CHeck if its below or equal to the target
                        if (totalCalorie >= calorie)
                        {
                            totalCalorie -= calorie;
                            pickedIndex[picking] = index;
                            found = 1;
                        }
                    }
                    break;
                case 1:
                    if (strcmp(recipesList[index].classification, "starter") == 0)
                    {
                        calorie = calculateCalories(recipesList, foodList, *foodListCount, index);
    
                        // CHeck if its below or equal to the target
                        if (totalCalorie >= calorie)
                        {
                            totalCalorie -= calorie;
                            pickedIndex[picking] = index;
                            found = 1;
                        }
                    }
                    break;
                case 2:
                    if (strcmp(recipesList[index].classification, "dessert") == 0)
                    {
                        calorie = calculateCalories(recipesList, foodList, *foodListCount, index);
    
                        // CHeck if its below or equal to the target
                        if (totalCalorie >= calorie)
                        {
                            totalCalorie -= calorie;
                            pickedIndex[picking] = index;
                            found = 1;
                        }
                    }
                    break;
                default:
                    displayInfo("ERROR");
                    break;
            }
    
            // Skips if still not below or equal for a specific classification
            if (tries == *recipesListCount || found == 1)
            {
                // Reset
                for (i = 0; i < *recipesListCount; i++)
                {
                    indexVal[i] = 0;
                }
    
                tries = 0;
                found = 0;
                picking++;
            }
    
        } while (picking < 3);
    
        for (i = 0; i < 3; i++)
        {
            if (pickedIndex[order[i]] != -1)
            {
                switch (order[i])
                {
                    case 0:
                        printf("[Recommended Main]\n");
                        break;
                    case 1:
                        printf("[Recommended Starter]\n");
                        break;
                    case 2:
                        printf("[Recommended Dessert]\n");
                        break;
                    default:
                        displayInfo("ERROR");
                        break;
                }
    
                displayRecipe(recipesList, foodList, *foodListCount, pickedIndex[order[i]]);
    
                if (i < 2)
                {
                    printf("\nType 'N' to next: ");
                    do {
                        scanf("%c", &ch);
                    } while (ch != 'N');
                }
            }
        }
    
        // if nothing found
        if (pickedIndex[0] == -1 && pickedIndex[1] == -1 && pickedIndex[2] == -1)
        {
            displayInfo("No available recipes are within your target calorie");
        }
    } else
    {
        displayInfo("No Existing Recipes To Recommend.");
    }
}
