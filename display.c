void displayBreaker()
{
    printf("|==================================================================================================|\n");
}

void displayError(char string[])
{
    printf("\nError: %s\n", string);
}

int displayConfirmation()
{
    int confirm = 0;
    string15 string;

    printf("Are you sure? Type \"YES\" to confirm.\n");
    getStrInput(string, 15);

    if (strcmp(string, "YES") == 0)
    {
        confirm = 1;
    }

    return confirm;
}