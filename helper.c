/*
This function display a large divider
*/
void displayBreaker()
{
    printf("|==================================================================================================|\n");
}

/*
This function display a small divider
*/
void displaySeparator()
{
    printf("--------------------------------------------------------------------\n");
}

/*
This function display a info text
@param string[] string the program what to send
*/
void displayInfo(char string[])
{
    printf("%s\n", string);
}

/*
This function display a confirmation text where user must enter 'Y' or 'N'
*/
int displayConfirmation()
{
    int confirm = 0;
    char ch, buffer;

    do {
        printf("Are you sure? [Y/N]: ");
        scanf("%c", &ch);
        scanf("%c", &buffer);

        if (ch == 'Y')
        {
            confirm = 1;
        }
    } while (ch != 'Y' && ch != 'N');

    return confirm;
}

/*
This function display a info text with a variable at the start
@param variable[] a string from a variable
@param string[] string the program what to send
*/
void displayInfoVar(char variable[], char string[])
{
    printf("\"%s\"", variable);
    printf(" %s\n", string);
}

/*
This function calculates the total calories on a recipe.
@param *recipesList A pointer to a struct that contains the array of recipe and the count of recipes
@param *foodList A pointer to a struct that contains the array of food items and the count of food items.
@param index The index in which the recipe is located
@return total calories
*/
float calculateCalories(recipesType *recipesList, foodItemsType *foodList, int foodListCount, int index)
{
    int i, j;
    int exit;
    int totalCal = 0;

    // Only calculates when there is an entry on ingredients
    if (foodListCount != 0)
    {
        // Loop through all of the ingredients needed in the recipe
        for (i = 0; i < recipesList[index].ingredientsCount; i++)
        {
            exit = 0;
            j = 0;
            
            // Loop through all of the ingredients in food list
            do {
                // Only adds when matched since no entry means 0 calories
                if (strcmp(recipesList[index].ingredients[i].Name, foodList[j].Name) == 0)
                {
                    exit = 1;
                    totalCal += foodList[j].Calories;   // Add Calories if matched
                }
                j++;
            } while (exit != 1 && j < foodListCount);
        }
    }

    return totalCal;
}

/*
This function displays all the information about a recipe
@param recipesList[] an array of recipes
@param foodList[] an array of ingredients
@param foorListCount number of ingredients in foodList[]
@param index the index of the specific recipe in the array
*/
void displayRecipe(recipesType recipesList[], foodItemsType foodList[], int foodListCount, int index)
{
    int i, j;
    int found = 0;

    // Name, serving size, calorie
    printf("%-25s%-10d%-10.2f\n", recipesList[index].dishName,
        recipesList[index].servingSize,
        calculateCalories(recipesList, foodList, foodListCount, index)
    );
    
    // Ingredients
    printf("Ingredients:\n");
    for (i = 0; i < recipesList[index].ingredientsCount; i++)
    {
        found = 0;
        // Quantity, Units and Name
        printf("%-10.2f%-20s%-25s", recipesList[index].ingredients[i].Quantity,
            recipesList[index].ingredients[i].Units,
            recipesList[index].ingredients[i].Name
        );

        // Loop and search if ingredient have calories in the food item list
        j = 0;
        while (j < foodListCount && found != 1)
        {
            if (strcmp(recipesList[index].ingredients[i].Name, foodList[j].Name) == 0)
            {
                found = 1;
                printf("%-10.2f\n", foodList[j].Calories);
            }
            j++;
        } 

        // If not found then calories is defaulted to 0
        if (found != 1)
        {
            printf("%-10.2f\n", 0.0);
        }
    }
    
    // Instructions
    printf("\nProcedure:\n");
    for (i = 0; i < recipesList[index].instructionsCount; i++)
    {
        printf("%d. %s\n", i+1,
            recipesList[index].instructions[i]
        );
    }
}

/*
    This function generates a random value ranged on a minimum and maximum value
    @param min - minimum limit of the random value
    @param max - maximum limit of the random value
    @return random Value which ranges from the given minimum and maximum value
*/
int randomValue(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

/*
This function reads input from scanf and put it in an array of characters.
@param string[] An array for the inputs
@param limit The limit of the array of characters
*/
void getStrInput(char string[], int limit)
{
    char ch;
    int i = 0;

    do {
        scanf("%c", &ch);
        if (ch != '\n' && i < limit)
        {
            string[i] = ch;
            i++;
        }
    } while (ch != '\n' && i < limit);
    string[i] = '\0';

}

/*
This function gets a string input from a file and put it in an array of strings
@param *fileptr The file pointer where the input is
@param string[] An array for the inputs
*/
void getStrInputFile(FILE *fileptr, char string[])
{
    int i = 0;
    char ch;

    do {
        fscanf(fileptr, "%c", &ch);
        if (ch != '\n')
        {
            string[i] = ch;
            i++;
        }
    } while (ch != '\n');
    string[i] = '\0';
}

/*
This function reads the accounts.txt and places the usernames and passwords accordingly.
@param username[] Array of usernames
@param password[] Array of passwords

Precondition: accounts.txt is already created
*/
int getAccounts(string50 username[], string50 password[])
{
    int i = 0;
    int j = 0;
    int end = 0;
    int numberOfAccount = 1;
    char ch;

    FILE *fileptr;
    fileptr = fopen("accounts.txt", "r");

    // Default account
    strcpy(username[0], "admin");
    strcpy(password[0], "ad1234");

    // Getting the usernames and passwords
    do {

        if (fscanf(fileptr, "%c", &ch) != -1)
        {
            if (i % 2 == 0)
            {
                // USERNAME
                if (ch == '\n')
                {
                    username[numberOfAccount][j] = '\0';
                    i++;
                    j=0;
                } else
                {
                    username[numberOfAccount][j] = ch;
                    j++;
                }
            } else
            {
                // PASSWORD
                if (ch == '\n')
                {
                    password[numberOfAccount][j] = '\0';
                    i++;
                    j=0;
                    numberOfAccount++;
                } else
                {
                    password[numberOfAccount][j] = ch;
                    j++;
                }
            }
        } else
        {
            end = 1;
        }
    } while (end != 1 && numberOfAccount < 20);

    fclose(fileptr);
    
    return numberOfAccount;
}

/*
This function updates the username and password array to the accounts.txt
@param username[] array of usernames
@param password[] array of passwords
@param numOfAcc the number of accounts
*/
void updateAccounts(string50 username[], string50 password[], int numOfAcc)
{
    int i;

    FILE *fileptr;
    fileptr = fopen("accounts.txt", "w");
    
    for (i = 1; i < numOfAcc; i++)
    {
        fprintf(fileptr, "%s", username[i]);
        fprintf(fileptr, "\n");
        fprintf(fileptr, "%s", password[i]);
        fprintf(fileptr, "\n");
    }

    fclose(fileptr);
}

/*
This function swaps two recipes information 
@param *a pointer to the first recipe
@param *b pointer to the second recipe
*/
void swapRecipe(recipesType *a, recipesType *b)
{
    recipesType temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

/*
This function swaps two ingredients information 
@param *a pointer to the first recipe
@param *b pointer to the second recipe
*/
void swapIngredient(foodItemsType *a, foodItemsType *b)
{
    foodItemsType temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

/*
This function swaps two instructions 
@param *a pointer to the first instruction
@param *b pointer to the second instruction
*/
void swapInstruction(string70 a, string70 b)
{
    string70 temp = "";

    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

/*
This function sorts recipes into alphabetical order based on Ascii value
@param recipesList[] the array of recipe
@param count number of recipes
*/
void sortRecipes(recipesType recipesList[], int count)
{
    int i, j;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            // If string 1 is larger than string 2 based on ascii value then swap
            if (strcmp(recipesList[j].dishName, recipesList[j+1].dishName) > 0)
            {
                swapRecipe(&(recipesList[j]), &(recipesList[j+1]));
            }
        }
    }
}