#include <stdio.h>
#include "variables.h"

/*
This function will make the user input the name, unit, quantity and calorie count.
*/
void AddFoodCalorieInfo(foodItemsType foodList)
{
    string20 strName;
    string15 strUnit;
    float quantity;
    float calorie;

    printf("Item Name: ");
    getStrInput(strName, 21);
    printf("Item Unit: ");
    getStrInput(strUnit, 21);
    
}

/*
This function...
*/
void ViewFoodCalorieChart()
{
    
}

/*
This function...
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
        printf("File name (at most 15 characters): ");
        do {
            getStrInput(filename, 16);  // 16 characters + 4 (.txt) + 1 (\0)
        } while (strcmp(filename, "") == 0);
        strcat(filename, ".txt");   // Concatinate ".txt" to the filename
    
        fileptr = fopen(filename, "w");
    
        // Loops until all food items is printed to the file
        for (i = 0; i < foodList.Count; i++)
        {
            fprintf(fileptr, "%s\n", foodList.ingredient[i].Name);
            fprintf(fileptr, "%.2f %s %.1f\n", foodList.ingredient[i].Quantity, foodList.ingredient[i].Units, foodList.ingredient[i].Calories);

            fprintf(fileptr, "\n");
        }
        fclose(fileptr);
    } else
    {
        displayError("No Existing Food Item");
    }
}

/*
This function...
*/
void LoadCalorieInfo()
{

}

/*
This function...
*/
void AddRecipe()
{

}

/*
This function...
*/
void ModifyRecipe()
{

}

// MORE SUB-FUNCTION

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
void ScanRecipes()
{

}

/*
This function...
*/
void SearchRecipeByTitle()
{

}

/*
This function saves all recipe to the file that the user specify.
@param recipesList A struct that contains an array of recipe and recipeCount.
*/
void ExportRecipes(recipesType recipesList)
{
    int i, j;
    string20 filename;
    FILE *fileptr;

    // Checks whether there is a recipe
    if (recipesList.recipeCount != 0)
    {
        /* Gets the filename */
        printf("File name (at most 15 characters): ");
        do {
            getStrInput(filename, 16);  // 16 characters + 4 (.txt) + 1 (\0)
        } while (strcmp(filename, "") == 0);
        strcat(filename, ".txt");   // Concatinate ".txt" to the filename
    
        fileptr = fopen(filename, "w");
    
        // Loops until all recipe is printed to the file
        for (i = 0; i < recipesList.recipeCount; i++)
        {
            fprintf(fileptr, "%s\n", recipesList.recipes[i].dishName);
            fprintf(fileptr, "%d %s\n", recipesList.recipes[i].servingSize, recipesList.recipes[i].classification);
            
            fprintf(fileptr, "Ingredients %d\n", recipesList.recipes[i].ingredientsCount);
            // Loops until all ingredients is printed
            for (j = 0; j < recipesList.recipes[i].ingredientsCount; j++)
            {
                fprintf(fileptr, "%.2f %s %s\n", recipesList.recipes[i].ingredients[j].Quantity, recipesList.recipes[i].ingredients[j].Units, recipesList.recipes[i].ingredients[j].Name);
            }
            
            fprintf(fileptr, "Steps %d\n", recipesList.recipes[i].intructionsCount);
            // Loops until all instruction (steps) is printed
            for (j = 0; j < recipesList.recipes[i].ingredientsCount; j++)
            {
                fprintf(fileptr, "%s\n", recipesList.recipes[i].intructions[j]);
            }
            fprintf(fileptr, "\n");
        }
        fclose(fileptr);
    } else
    {
        displayError("No Existing Recipe");
    }

}

/*
This function...
*/
void ImportRecipes()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}

/*
This function...
*/
void funcName()
{

}