/* VARIABLES */
#define MAX 50

typedef char string15[16];
typedef char string20[21];
typedef char string50[51];  // For Username and Password
typedef char string70[71];

struct foodItemTag
{
    string20 Name;
    float Quantity;
    string15 Units;
    float Calories;
};

typedef struct foodItemTag foodItemsType;

struct recipesTag
{
    string20 dishName;
    string15 classification;
    foodItemsType ingredients[20];
    string70 instructions[15];
    int servingSize;

    int ingredientsCount;
    int instructionsCount;
};

typedef struct recipesTag recipesType;