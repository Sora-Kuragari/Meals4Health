/*
This function reads the accounts.txt and places the usernames and passwords accordingly.
@Precondition: accounts.txt is already created
*/
int getAccounts(string50 username[], string50 password[])
{
    int i;
    int numberOfAccount;
    string50 input;

    FILE *fileptr;
    fileptr = fopen("accounts.txt", "r");

    fscanf(fileptr, "%d", &numberOfAccount);

    // Getting the usernames and passwords
    i = 0;
    do
    {
        fscanf(fileptr, "%s", input);

        if (i % 2 == 0)
        {
            strcpy(username[i/2], input);
        } else
        {
            strcpy(password[i/2], input);
        }

        i++;

    } while (i < (numberOfAccount*2));
    
    
    return numberOfAccount;
}