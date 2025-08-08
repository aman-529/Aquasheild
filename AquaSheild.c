#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ID_LEN 20
#define UMBRELLA_FILE "umbrellas.txt"
#define USER_FILE "users.txt"

// Structure for Umbrella
typedef struct Umbrella {
    int id;
    struct Umbrella* next;
} Umbrella;

// Structure for User
typedef struct User {
    char name[MAX_NAME_LEN];
    char student_id[MAX_ID_LEN];
    int rented_umbrella_id;
    struct User* next;
} User;

// Global variables
Umbrella* umbrella_stack = NULL;
User* registered_users = NULL;

// Function Prototypes

void load_umbrellas();
void save_umbrellas();
void load_users();
void save_users();
void push_umbrella(int id);
int pop_umbrella();
int umbrella_exists(int id);
void add_umbrella();
void delete_umbrella(int id);
void register_user(char* name, char* student_id);
User* find_user(char* student_id);
void rent_umbrella(char* student_id);
void return_umbrella(char* student_id, int umbrella_id);
void report_lost_umbrella(char* student_id, int umbrella_id);
void admin_panel();
void user_panel();
void display_total_umbrella_count();
void search_user();
void free_memory();


int main() {
    load_umbrellas();
    load_users();

    int section;
    while (1) {
        printf("\tWelcome to AquaSheild\nAn Umbrella Rental Management System\n\n1. Admin Panel\n2. User Panel\n3. Exit\n");
        printf("\nSelect your panel: ");
        scanf("%d", &section);
        switch (section) {
            case 1:
                admin_panel();
                break;
            case 2:
                user_panel();
                break;
            case 3:
                save_umbrellas();
                save_users();
                free_memory();
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

// Function to load umbrellas from file
void load_umbrellas() {
    FILE* file = fopen(UMBRELLA_FILE, "rb");
    if (file) {
        int id;
        while (fread(&id, sizeof(int), 1, file)) {
            push_umbrella(id);
        }
        fclose(file);
    }
}

// Function to save umbrellas to file
void save_umbrellas() {
    FILE* file = fopen(UMBRELLA_FILE, "wb");
    if (file) {
        Umbrella* temp = umbrella_stack;
        while (temp) {
            fwrite(&temp->id, sizeof(int), 1, file);
            temp = temp->next;
        }
        fclose(file);
    }
}

// Function to load users from file
void load_users() {
    FILE* file = fopen(USER_FILE, "rb");
    if (file) {
        User temp_user;
        while (fread(&temp_user, sizeof(User), 1, file)) {
            User* new_user = (User*)malloc(sizeof(User));
            *new_user = temp_user;
            new_user->next = registered_users;
            registered_users = new_user;
        }
        fclose(file);
    }
}

// Function to save users to file
void save_users() {
    FILE* file = fopen(USER_FILE, "wb");
    if (file) {
        User* temp = registered_users;
        while (temp) {
            fwrite(temp, sizeof(User), 1, file);
            temp = temp->next;
        }
        fclose(file);
    }
}

// Function to check if an umbrella ID exists
int umbrella_exists(int id) {
    Umbrella* temp = umbrella_stack;
    while (temp) {
        if (temp->id == id) {
            return 1; // Exists
        }
        temp = temp->next;
    }
    return 0; // Does not exist
}

// Function to push umbrella onto the stack
void push_umbrella(int id) {
    if (umbrella_exists(id)) {
        printf("Umbrella with ID %d already exists.\n", id);
        return;
    }
    Umbrella* new_umbrella = (Umbrella*)malloc(sizeof(Umbrella));
    new_umbrella->id = id;
    new_umbrella->next = umbrella_stack;
    umbrella_stack = new_umbrella;
}

// Function to pop umbrella from the stack
int pop_umbrella() {
    if (umbrella_stack == NULL) {
        return -1; // No umbrellas available
    }
    Umbrella* temp = umbrella_stack;
    int id = temp->id;
    umbrella_stack = umbrella_stack->next;
    free(temp);
    return id;
}

// Function to add umbrella
void add_umbrella() {
    int n, id;
    printf("How many umbrellas do you want to add? ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter umbrella ID: ");
        scanf("%d", &id);
        push_umbrella(id);
    }
    printf("%d umbrellas processed successfully.\n", n);
}

// Function to delete umbrella
void delete_umbrella(int id) {
    Umbrella* temp = umbrella_stack;
    Umbrella* prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL) {
                umbrella_stack = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            printf("Umbrella with ID %d deleted.\n", id);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Umbrella with ID %d not found.\n", id);
}

// Function to register user
void register_user(char* name, char* student_id) {
    if (find_user(student_id) != NULL) {
        printf("User with Student ID %s already exists.\n", student_id);
        return;
    }
    User* new_user = (User*)malloc(sizeof(User));
    strcpy(new_user->name, name);
    strcpy(new_user->student_id, student_id);
    new_user->rented_umbrella_id = -1; // No umbrella rented initially
    new_user->next = registered_users;
    registered_users = new_user;
    printf("User %s registered successfully.\n", name);
}

// Function to find user by student ID
User* find_user(char* student_id) {
    User* temp = registered_users;
    while (temp != NULL) {
        if (strcmp(temp->student_id, student_id) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// Function to rent umbrella
void rent_umbrella(char* student_id) {
    User* user = find_user(student_id);
    if (user == NULL) {
        printf("User not registered. Please register first.\n");
        return;
    }
    if (user->rented_umbrella_id != -1) {
        printf("User has already rented an umbrella with ID %d.\n", user->rented_umbrella_id);
        return;
    }
    int umbrella_id = pop_umbrella();
    if (umbrella_id == -1) {
        printf("No umbrellas available for rent.\n");
        return;
    }
    user->rented_umbrella_id = umbrella_id;
    printf("Umbrella with ID %d rented to user %s.\n", umbrella_id, user->name);
}

// Function to return umbrella
void return_umbrella(char* student_id, int umbrella_id) {
    User* user = find_user(student_id);
    if (user == NULL || user->rented_umbrella_id != umbrella_id) {
        printf("Invalid return request.\n");
        return;
    }
    user->rented_umbrella_id = -1; // Reset rented umbrella
    push_umbrella(umbrella_id); // Return umbrella to stack
    printf("Umbrella with ID %d returned successfully.\n", umbrella_id);
}

// Function to report lost umbrella
void report_lost_umbrella(char* student_id, int umbrella_id) {
    User* user = find_user(student_id);
    if (user == NULL || user->rented_umbrella_id != umbrella_id) {
        printf("Invalid lost umbrella report.\n");
        return;
    }
    user->rented_umbrella_id = -1; // Reset rented umbrella
    printf("Umbrella with ID %d reported lost. A fine will be issued.\n", umbrella_id);
}

// Function to display total umbrella count
void display_total_umbrella_count() {
    int count = 0;
    Umbrella* temp = umbrella_stack;
    while (temp) {
        count++;
        temp = temp->next;
    }
    printf("Total umbrellas available: %d\n", count);
}

// Function to search user by Student ID and show rented umbrella
void search_user() {
    char student_id[MAX_ID_LEN];
    printf("Enter Student ID to search: ");
    getchar(); // Consume newline left in input buffer
    fgets(student_id, MAX_ID_LEN, stdin);
    student_id[strcspn(student_id, "\n")] = '\0';

    User* user = find_user(student_id);
    if (user == NULL) {
        printf("No user found with Student ID %s.\n", student_id);
    } else {
        printf("User Name: %s\n", user->name);
        printf("Student ID: %s\n", user->student_id);
        if (user->rented_umbrella_id != -1) {
            printf("Rented Umbrella ID: %d\n", user->rented_umbrella_id);
        } else {
            printf("No umbrella currently rented.\n");
        }
    }
}
void view_registered_users() {
    if (!registered_users) {
        printf("No users registered yet.\n");
        return;
    }

    int user_count = 0;
    User* temp = registered_users;

    printf("\nRegistered Users:\n");
    printf(" %-20s %-15s %-10s\n", "Name", "Student ID", "Umbrella ID");
    printf("-----------------------------------------------------\n");

    while (temp) {
        printf(" %-20s %-15s %-10d\n", temp->name, temp->student_id,
               temp->rented_umbrella_id == -1 ? 0 : temp->rented_umbrella_id);
        user_count++;
        temp = temp->next;
    }

    printf("Total Registered Users: %d\n", user_count);
}
// Admin panel
void admin_panel() {
    int choice, id;
    while (1) {
        printf("\nAdmin Panel:\n1. Add Umbrella\n2. Delete Umbrella\n3. Display Total Umbrella Count\n4. Search User by Student ID\n5. View All Registered Users\n6. Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_umbrella();
                break;
            case 2:
                printf("Enter umbrella ID to delete: ");
                scanf("%d", &id);
                delete_umbrella(id);
                break;
            case 3:
                display_total_umbrella_count();
                break;
            case 4:
                search_user();
                break;
            case 5:
                view_registered_users();
                break;
            case 6:
                return;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}

// User panel
void user_panel() {
    int choice, umbrella_id;
    char name[MAX_NAME_LEN], student_id[MAX_ID_LEN];
    while (1) {
        printf("\nUser Panel:\n1. Register\n2. Rent Umbrella\n3. Return Umbrella\n4. Report Lost Umbrella\n5. Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter your name: ");
                getchar();
                fgets(name, MAX_NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0';

                printf("Enter your Student ID: ");
                fgets(student_id, MAX_ID_LEN, stdin);
                student_id[strcspn(student_id, "\n")] = '\0';

                register_user(name, student_id);
                break;
            case 2:
                printf("Enter your Student ID: ");
                getchar();
                fgets(student_id, MAX_ID_LEN, stdin);
                student_id[strcspn(student_id, "\n")] = '\0';
                rent_umbrella(student_id);
                break;
            case 3:
                printf("Enter your Student ID: ");
                getchar();
                fgets(student_id, MAX_ID_LEN, stdin);
                student_id[strcspn(student_id, "\n")] = '\0';
                printf("Enter Umbrella ID to return: ");
                scanf("%d", &umbrella_id);
                return_umbrella(student_id, umbrella_id);
                break;
            case 4:
                printf("Enter your Student ID: ");
                getchar();
                fgets(student_id, MAX_ID_LEN, stdin);
                student_id[strcspn(student_id, "\n")] = '\0';
                printf("Enter lost Umbrella ID: ");
                scanf("%d", &umbrella_id);
                report_lost_umbrella(student_id, umbrella_id);
                break;
            case 5:
                return;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}

// Free all allocated memory
void free_memory() {
    while (umbrella_stack) {
        Umbrella* temp = umbrella_stack;
        umbrella_stack = umbrella_stack->next;
        free(temp);
    }
    while (registered_users) {
        User* temp = registered_users;
        registered_users = registered_users->next;
        free(temp);
    }
}


