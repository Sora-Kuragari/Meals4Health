void displayBreaker()
{
    printf("|==================================================================================================|\n");
}

void displaySeparator()
{
    printf("---------------------------------------\n");
}

void displayInfo(char string[])
{
    printf("\n%s\n", string);
}

int displayConfirmation()
{
    int confirm = 0;
    string15 string;

    printf("Are you sure? Type \"YES\" to confirm. > ");
    getStrInput(string, 15);

    if (strcmp(string, "YES") == 0)
    {
        confirm = 1;
    }

    return confirm;
}

void displayInfoVar(char variable[], char string[])
{
    printf("\"%s\"", variable);
    printf(" %s\n", string);
}