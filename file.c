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
    int numberOfAccount = 0;
    char ch;

    FILE *fileptr;
    fileptr = fopen("accounts.txt", "r");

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

void updateAccounts(string50 username[], string50 password[], int numOfAcc)
{
    int i;

    FILE *fileptr;
    fileptr = fopen("accounts.txt", "w");
    
    for (i = 0; i < numOfAcc; i++)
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
void swapRecipe(dishType *a, dishType *b)
{
    dishType temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

/*
This function swaps two ingredients information 
@param *a pointer to the first recipe
@param *b pointer to the second recipe
*/
void swapIngredient(ingredientsType *a, ingredientsType *b)
{
    ingredientsType temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

/*
This function swaps two instructions 
@param *a pointer to the first instruction
@param *b pointer to the second instruction
*/
void swapInstruction(string70 *a, string70 *b)
{
    string70 temp;

    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}