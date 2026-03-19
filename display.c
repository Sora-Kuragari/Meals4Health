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
    char ch;

    do {
        printf("Are you sure? [Y/N]: ");
        scanf("%c", &ch);

        if (ch == 'Y')
        {
            confirm = 1;
        }
    } while (ch != 'Y' && ch != 'N');

    return confirm;
}

void displayInfoVar(char variable[], char string[])
{
    printf("\"%s\"", variable);
    printf(" %s\n", string);
}