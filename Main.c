

// CSE 115 Project – Bank Management System

# include <stdio.h>
# include <string.h>
# include <stdlib.h>    //system("cls")
# include <time.h>
# define MAX_USERS 50

typedef struct
{
    char name[30];
    char password[10];
    float balance;
    char DOB[11];   // dd-mm-yy
}user;

typedef struct
{
    char emp_name[30];
    int emp_id;
}Employees;

typedef struct
{
    char name[100];
    float deposit;
    float withdraw;
    char time[30];
}transaction;

// Functions for file handling
int writeEmployees(Employees Employeess[], int EmployeeCount, char filename[]);
int readEmployees(Employees Employeess[], char filename[]);
int writeUsers(user users[], int userCount, char filename[]);
int readUsers(user users[], char filename[]);
int readStatements(transaction user[], char filename[]);



// Function for Main Menu
void MainMenu();

// Functions for Admin
void AdminLogin();
void AdminView();
void EmployeeRegister();
void ViewAllEmployees();
void DeleteEmployees();


// Functions for Employees
void EmployeeLogin();
void EmployeeView();
void viewAllUsers();
void viewUserDetails();
void transactionHistory();
void AddUser();
void deleteUser();

// Functions for Users
void userLogin();
void deposit(user editedUser[], int numUsers, int userIndex);
void withdraw(user editedUser[], int numUsers, int userIndex);
void showUserBalance(user editedUser[], int numUsers, int userIndex);
void showUserDetails(user editedUser[], int numUsers, int userIndex);
void resetUserPassword(user editedUser[], int numUsers, int userIndex);


int main()
{
    MainMenu();
    return 0;
}

void MainMenu()                 // Main Menu
{
    int choice;
    while(1)
    {
        system("cls");        // clear console screen
        printf("------------------------------------\n");
        printf("\tNSU BANK MANAGEMENT SYSTEM\n");
        printf("------------------------------------\n");
        printf("\t1.Admin Login\n");
        printf("\t2.Employee Login\n");
        printf("\t3.User Login\n");
        printf("\t4.Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice)
        {
            case 1:
                AdminLogin();
                break;
            case 2:
                EmployeeLogin();
                break;
            case 3:
                userLogin();
                break;
            case 4:
                system("cls");
                return;
                break;
            default:
                printf("Wrong input! Press enter to try again.");
                getchar();
                continue;
        }
    }
}

void AdminLogin()                   // Admin Login
{
    system("cls");
    char admin_name[25], admin_pass[25];
    printf("---------------------------\n");
    printf("\tADMIN LOGIN\n");
    printf("---------------------------\n");
    printf("\n\tEnter Admin Username: ");
    gets (admin_name);
    printf("\n\tEnter Password: ");
    gets (admin_pass);
    if (strcmp (admin_name, "admin") == 0 && strcmp (admin_pass, "1234") == 0)
    {
        AdminView();
    }
    else
    {
        printf("\nWrong credentials! Press enter to try again.\n");
        getchar();
        AdminLogin();
    }
}

void AdminView()
{
    int choice;
    while (1)
    {
        system("cls");
        printf("--------------------------------------\n");
        printf("\tWELCOME TO ADMIN PANEL\n");
        printf("--------------------------------------\n");
        printf("\t1.Add Employees\n");
        printf("\t2.View Employees\n");
        printf("\t3.Delete Employees\n");
        printf("\t4.Log out\n");


        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice)
        {
            case 1:
                EmployeeRegister();
                break;
            case 2:
                ViewAllEmployees();
                break;
            case 3:
                DeleteEmployees();
                break;
            case 4:
                return;
            default:
                printf("Wrong input! Press enter to try again.");
                getchar();
                continue;
        }
    }
}

void EmployeeRegister()
{
    system("cls");
    int i;
    Employees employees[MAX_USERS];
    Employees newEmployee;
    int numEmployees = readEmployees(employees, "employees.txt");

    printf("Enter name of employee: ");
    gets(newEmployee.emp_name);


    for (i = 0; i < numEmployees; i++)
    {
        if (strcmp(employees[i].emp_name, newEmployee.emp_name) == 0)
        {
            printf("\nThis username is already registered! Please choose another name.\n");
            getchar();
            return;
        }
    }

    printf("Enter ID: ");
    scanf("%d", &newEmployee.emp_id);
    getchar();

    FILE *fp = fopen("employees.txt", "a");
    fprintf(fp, "Employee name - %s\nID - %d\n",
            newEmployee.emp_name, newEmployee.emp_id);
    fclose(fp);

    printf("\nEmployee Registration successful! Press enter to continue.\n");
    getchar();
    return;
}

void ViewAllEmployees()
{
    system("cls");
    Employees Employees[MAX_USERS];
    int numEmployees = readEmployees(Employees, "employees.txt");

    printf("List of all employees:\n");
    for (int i = 0; i < numEmployees; i++)
    {
        printf("Employee %d: %s\n", i + 1, Employees[i].emp_name);
        printf("     ID   : %d\n\n",Employees[i].emp_id);
    }
    printf("\nPress enter to go back to admin menu.\n");
    getchar();
}

void DeleteEmployees()
{
    system("cls");
    Employees Employees[MAX_USERS];
    int numEmployees = readEmployees(Employees, "employees.txt");

    char name[100];
    printf("Enter the name of the employee to delete: ");
    gets(name);

    int found = 0;
    for (int i = 0; i < numEmployees; i++)
    {
        if (strcmp(Employees[i].emp_name, name) == 0)
        {
            found = 1;
            for (int j = i; j < numEmployees - 1; j++)
            {
                Employees[j] = Employees[j + 1];
            }
            numEmployees--;
            break;
        }
    }

    if (found)
    {
        writeEmployees(Employees, numEmployees, "employees.txt");
        printf("Employee deleted successfully! Press enter to go back to admin menu.\n");
        getchar();
        return;
    }
    else
    {
        int login_choice = 0;
        printf("User not found!\n");
        printf("1.Try again.\n");
        printf("2.Employee menu.\n");
        scanf("%d", &login_choice);
        getchar();
        switch (login_choice)
        {
        case 1:
            DeleteEmployees();
            break;
        case 2:
            return;
            break;
        }
    }
}

void EmployeeLogin()
{
    system("cls");
    Employees Employees[MAX_USERS];
    int numEmployees = readEmployees(Employees, "employees.txt");

    char name[30];
    int ID;
    int found = 0;

    printf("---------------------------\n");
    printf("\tEmployee LOGIN\n");
    printf("---------------------------\n");

    while (found==0)
    {

        printf("\nEnter Employee Username: ");
        gets(name);
        printf("Enter Employee ID: ");
        scanf("%d", &ID);
        getchar(); // consume leftover newline

        for (int i = 0; i < numEmployees; i++)
        {
            if (strcmp(name, Employees[i].emp_name) == 0 && ID == Employees[i].emp_id)
            {
                found = 1;
                break;
            }
        }

        if (found==0)
        {
            int login_choice = 0;
            printf("Wrong Credentials!\n");
            printf("1.Try again.\n");
            printf("2.Go Back to Main menu.\n");
            scanf("%d", &login_choice);
            getchar();
            switch (login_choice)
            {
                case 1:
                EmployeeLogin();
                break;
                case 2:
                MainMenu();
                break;
            }
        }
    }

    EmployeeView();
}


void EmployeeView()

{
    int choice;

    while (1)
    {
        system("cls");
        printf("-------------------------------------------------------------------------\n");
        printf("\tYOU HAVE SUCCESSFULLY LOGGED IN! WELCOME TO Employee PANEL\n");

        printf("-------------------------------------------------------------------------\n\n");
        printf("\t1.View All Users\n");
        printf("\t2.View User Details\n");
        printf("\t3.View All Transactions\n");
        printf("\t4.Add User\n");
        printf("\t5.Delete user\n");
        printf("\t6.Logout\n");

        printf("\n\tEnter your choice:");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
        case 1:
            viewAllUsers();
            break;
        case 2:
            viewUserDetails();
            break;
        case 3:
            transactionHistory();
            break;
        case 4:
            AddUser();
            break;
        case 5:
            deleteUser();
            break;
        case 6:
            MainMenu();
            break;
        default:
            printf("Wrong input! Press enter to try again.");
            getchar();
            continue;
        }
    }
}

void viewAllUsers()
{
    system("cls");
    user users[MAX_USERS];
    int numUsers = readUsers(users, "users.txt");

    printf("List of all users:\n");
    for (int i = 0; i < numUsers; i++)
    {
        printf("User %d: %s\n", i + 1, users[i].name);
    }
    printf("\nPress enter to go back to Employee menu.\n");
    getchar();
}

void viewUserDetails()
{
    system("cls");
    user users[MAX_USERS];
    int numUsers = readUsers(users, "users.txt");

    char name[100];
    printf("Enter the name of the user to view details: ");
    gets(name);

    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].name, name) == 0)
        {
            printf("Account Holder Name: %s\n", users[i].name);
            printf("Date of Birth: %s\n", users[i].DOB);
            printf("Current Balance: %.2f\n", users[i].balance);
            printf("\nPress enter to go back to Employee menu.\n");
            getchar();
            return;
        }
    }

    int login_choice = 0;
    printf("User not found!\n");
    printf("1.Try again.\n");
    printf("2.Employee menu.\n");
    scanf("%d", &login_choice);
    getchar();
    switch (login_choice)
    {
    case 1:
        viewUserDetails();
        break;
    case 2:
        return;
    }
}

void transactionHistory()
{
    system("cls");
    transaction trans[MAX_USERS];
    int numTrans = readStatements(trans, "transaction_history.txt");

    float totalDeposit = 0, totalWithdraw = 0;

    printf("-------------------------------------------------------------------------------\n");
    printf("S.No   %-20s %-10s %-10s %-25s\n", "Name", "Deposit", "Withdraw", "Time");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < numTrans; i++)
    {
        printf("%-6d %-20s %-10.2f %-10.2f %-25s\n",
               i + 1, trans[i].name, trans[i].deposit, trans[i].withdraw, trans[i].time);
        totalDeposit += trans[i].deposit;
        totalWithdraw += trans[i].withdraw;
    }

    printf("-------------------------------------------------------------------------------\n");
    printf("TOTAL  %-20s %-10.2f %-10.2f\n", "", totalDeposit, totalWithdraw);
    printf("-------------------------------------------------------------------------------\n");

    printf("\nPress enter to go back to previous menu.\n");
    getchar();
}



void AddUser()
{
    system("cls");

    user users[MAX_USERS];
    user newUser;
    int numUsers = readUsers(users, "users.txt");

    printf("----------------------------------\n");
    printf("\tADD NEW USER\n");
    printf("----------------------------------\n");


    printf("Enter username: ");
    gets(newUser.name);

    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].name, newUser.name) == 0)
        {
            printf("\nUsername already exists!\n");
            printf("Press enter to try again.\n");
            getchar();
            return;
        }
    }


    printf("Enter password: ");
    gets(newUser.password);

    printf("Enter Date of Birth (dd-mm-yy): ");
    gets(newUser.DOB);
    newUser.DOB[strcspn(newUser.DOB, "\n")] = '\0';

    printf("Enter initial balance: ");
    scanf("%f", &newUser.balance);
    getchar();

    FILE *fp = fopen("users.txt", "a");
    fprintf(fp, "Account holder name - %s\nPassword - %s\nDate of birth - %s\nBalance - %.2f\n\n",
            newUser.name, newUser.password, newUser.DOB, newUser.balance);
    fclose(fp);

    printf("\nUser added successfully!\n");
    printf("Press enter to return to Employee menu.\n");
    getchar();
}

void deleteUser()
{
    system("cls");
    user users[MAX_USERS];
    int numUsers = readUsers(users, "users.txt");

    char name[100];
    printf("Enter the name of the user to delete: ");
    gets(name);

    int found = 0;
    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].name, name) == 0)
        {
            found = 1;
            for (int j = i; j < numUsers - 1; j++)
            {
                users[j] = users[j + 1];
            }
            numUsers--;
            break;
        }
    }

    if (found)
    {
        writeUsers(users, numUsers, "users.txt");
        printf("User deleted successfully! Press enter to go back to Employee menu.\n");
        getchar ();
        return;
    }
    else
    {
        int login_choice = 0;
        printf("User not found!\n");
        printf("1.Try again.\n");
        printf("2.Employee menu.\n");
        scanf("%d", &login_choice);
        getchar();
        switch (login_choice)
        {
        case 1:
            deleteUser();
            break;
        case 2:
            return;
            break;
        }
    }
}

void userLogin()
{
    system("cls");
    user editedUser[50];
    int numUsers = readUsers(editedUser, "users.txt");
    int userExists = 0;
    int userIndex;
    int choice;

    char name[100];
    char password[25];

    printf("Enter your name:");
    gets(name);
    printf("Enter your password:");
    gets(password);

    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(editedUser[i].name, name) == 0 && strcmp(editedUser[i].password, password) == 0)
        {
            userExists = 1;
            userIndex = i;
            break;
        }
    }
    if (userExists == 1)
    {
        while (1)
        {
            system("cls");
            printf("------------------------------------\n");
            printf("\tSUCCESSFULLY LOGGED IN\n");
            printf("------------------------------------\n");

            printf("\t1.Deposit\n");
            printf("\t2.Withdraw\n");
            printf("\t3.Show Balance\n");
            printf("\t4.Show Account Details\n");
            printf("\t5.Reset Password\n");
            printf("\t6.Logout\n");

            printf("\n\tEnter your choice:");
            scanf("%d", &choice);
            getchar();

            switch (choice)
            {
            case 1:
                deposit(editedUser, numUsers, userIndex);
                break;
            case 2:
                withdraw(editedUser, numUsers, userIndex);
                break;
            case 3:
                showUserBalance(editedUser, numUsers, userIndex);
                break;
            case 4:
                showUserDetails(editedUser, numUsers, userIndex);
                break;
            case 5:
                resetUserPassword(editedUser, numUsers, userIndex);
                break;
            case 6:
                printf("\nLogging out...\n");
                MainMenu();
                return;

            default:
                printf("Wrong input! Press enter to try again.");
                getchar();
                continue;
            }
        }
    }
    else
    {
        int login_choice = 0;
        printf("\nWrong credentials.\n");
        printf("1.Try again.\n");
        printf("2.Main menu.\n");
        scanf("%d", &login_choice);
        getchar();
        switch (login_choice)
        {
        case 1:
            userLogin();
            break;
        case 2:
            return;
            break;
        }
    }
}


void deposit(user editedUser[], int numUsers, int userIndex)
{
    FILE *fp;
    time_t currentTime;
    char *currentTimeInString;

    currentTime = time(NULL);

    currentTimeInString = ctime(&currentTime);

    system("cls");
    float amount;
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);
    getchar();

    editedUser[userIndex].balance += amount;

    printf("Deposit successful! New balance: %.2f\n", editedUser[userIndex].balance);
    writeUsers(editedUser, numUsers, "users.txt");
    printf("\nPress enter to go back to previous menu.\n");

    fp = fopen("transaction_history.txt", "a");

    fprintf(fp, "Account holder name - %s\n", editedUser[userIndex].name);
    fprintf(fp, "Deposit - %.2f\n", amount);
    fprintf(fp, "Withdraw - %.2f\n", 0.00);
    fprintf(fp, "Time - %s\n\n", currentTimeInString);
    fclose(fp);
    getchar();
}

void withdraw(user editedUser[], int numUsers, int userIndex)
{
    FILE *fp;
    time_t currentTime;
    char *currentTimeInString;

    currentTime = time(NULL);

    currentTimeInString = ctime(&currentTime);

    system("cls");
    float amount;
    do
    {
        printf("Enter amount to withdraw: ");
        scanf("%f", &amount);
        getchar();
        if (editedUser[userIndex].balance < amount)
        {
            int login_choice = 0;
            printf("Withdraw insuccessful! Current balance: %.2f\n", editedUser[userIndex].balance);
            printf("1.Try again.\n");
            printf("2.Previous menu.\n");
            scanf("%d", &login_choice);
            getchar();
            switch (login_choice)
            {
            case 1:
                system("cls");
                continue;
                break;
            case 2:
                return;
                break;
            }
        }
    } while (editedUser[userIndex].balance < amount);

    editedUser[userIndex].balance -= amount;
    printf("Withdraw successful! New balance: %.2f\n", editedUser[userIndex].balance);
    writeUsers(editedUser, numUsers, "users.txt");
    printf("\nPress enter to go back to previous menu.\n");

    fp = fopen("transaction_history.txt", "a");
    fprintf(fp, "Account holder name - %s\n", editedUser[userIndex].name);
    fprintf(fp, "Deposit - %.2f\n", 0.00);
    fprintf(fp, "Withdraw - %.2f\n", amount);
    fprintf(fp, "Time - %s\n\n", currentTimeInString);
    fclose(fp);
    getchar();
}

void showUserBalance(user editedUser[], int numUsers, int userIndex)
{
    system("cls");
    printf("Your current balance is: %.2f\n", editedUser[userIndex].balance);
    printf("\nPress enter to go back to previous menu.\n");
    getchar();
}

void showUserDetails(user editedUser[], int numUsers, int userIndex)
{
    system("cls");
    printf("Account Holder Name: %s\n", editedUser[userIndex].name);
    printf("Date of Birth: %s\n", editedUser[userIndex].DOB);
    printf("Current Balance: %.2f\n", editedUser[userIndex].balance);
    printf("\nPress enter to go back to previous menu.\n");
    getchar();
}

void resetUserPassword(user editedUser[], int numUsers, int userIndex)
{
    system("cls");
    char newPassword[25];
    printf("Enter new password: ");
    gets(newPassword);
    strcpy(editedUser[userIndex].password, newPassword);
    writeUsers(editedUser, numUsers, "users.txt");
    printf("Password reset successful! Press enter to go back to previous menu.\n");
    getchar();
}

int readEmployees(Employees employees[], char filename[])
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
        return 0;

    int count = 0;

    while (count < MAX_USERS &&
           fscanf(fp, " Employee name - %29[^\n]", employees[count].emp_name) == 1)
    {
        fscanf(fp, " ID - %d", &employees[count].emp_id);
        count++;
    }

    fclose(fp);
    return count;
}

int writeEmployees(Employees employees[], int numEmployees, char filename[])
{
    FILE *fp = fopen(filename, "w");
    if (!fp) return 0;

    for (int i = 0; i < numEmployees; i++)
    {
        fprintf(fp, "Employee name - %s\nID - %d\n", employees[i].emp_name, employees[i].emp_id);
    }

    fclose(fp);
    return numEmployees;
}


int readUsers(user users[], char filename[])
{
    FILE *fp = fopen(filename, "r");

    int userCount = 0;

    while (userCount < MAX_USERS && fscanf(fp, " Account holder name - %99[^\n]", users[userCount].name) == 1)
    {
        fscanf(fp, " Password - %24[^\n]", users[userCount].password);

        fscanf(fp, " Date of birth - %10[^\n]", users[userCount].DOB);

        fscanf(fp, " Balance - %f", &users[userCount].balance);

        userCount++;
    }

    fclose(fp);
    return userCount;
}

int writeUsers(user users[], int userCount, char filename[])
{
    FILE *fp = fopen(filename, "w");

    for (int i = 0; i < userCount; i++)
    {
        fprintf(fp, "Account holder name - %s\n", users[i].name);
        fprintf(fp, "Password - %s\n", users[i].password);
        fprintf(fp, "Date of birth - %s\n", users[i].DOB);
        fprintf(fp, "Balance - %.2f\n\n", users[i].balance);
    }

    fclose(fp);
    return userCount;
}

int readStatements(transaction user[], char filename[])
{
    FILE *fp = fopen(filename, "r");

    int userCount = 0;

    while (userCount < MAX_USERS && fscanf(fp, " Account holder name - %99[^\n]", user[userCount].name) == 1)
    {
        fscanf(fp, " Deposit - %f", &user[userCount].deposit);

        fscanf(fp, " Withdraw - %f", &user[userCount].withdraw);

        fscanf(fp, " Time - %29[^\n]", user[userCount].time);

        userCount++;
    }

    fclose(fp);
    return userCount;
}








