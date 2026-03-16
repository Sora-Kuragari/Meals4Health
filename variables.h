/* VARIABLES */
#define MAX 50

typedef char string15[16];
typedef char string20[21];
typedef char string50[51];  // For Username and Password
typedef char string70[71];

struct ingredientsTag
{
    string20 Name;
    float Quantity;
    string15 Units;
    float Calories;
};

typedef struct ingredientsTag ingredientsType;

struct foodItemTag
{
    ingredientsType ingredient[50];
    int Count;
};

typedef struct foodItemTag foodItemsType;

struct dishTag
{
    string20 dishName;
    string15 classification;
    ingredientsType ingredients[20];
    string70 instructions[15];
    int servingSize;

    int ingredientsCount;
    int instructionsCount;
};

typedef struct dishTag dishType;

struct recipesTag
{
    dishType recipes[50];
    int Count;
};

typedef struct recipesTag recipesType;