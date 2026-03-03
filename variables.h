/* VARIABLES */
typedef char unitName[16];
typedef char itemName[21];
typedef char instructionType[71];
typedef char string50[51];  // For Username and Password

struct ingredientsTag
{
    itemName Name;
    float Quantity;
    unitName Units;
};

struct dishTag
{
    itemName dishName;
    struct ingredientsTag ingredients[20];
    instructionType intructions;
};